// SPDX-License-Identifier: GPL-3.0-or-later
// ixi audio template (from SonicPen) — message thread <-> audio thread without locks:
//  - small commands (play, stop, seek…) through a lock-free FIFO;
//  - a big immutable object (a score, a sample map, a wavetable…) handed over by pointer. The message
//    thread owns every published object and frees one only once the audio thread uses a newer one, so the
//    audio thread never allocates, frees or locks.
//
// Command: any trivially copyable struct. Data: any struct; it gets a `generation` counter here.
//
//   // message thread                          // audio thread (processBlock)
//   bridge.send ({ Cmd::Play });                bridge.drain ([&] (const Cmd& c) { … });
//   bridge.publish (std::move (newScore));      if (auto* s = bridge.take()) engine.setScore (*s);
//   (call bridge.collect() from a timer too, so old objects are freed while nothing is published)
#pragma once

#include <juce_core/juce_core.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <memory>
#include <type_traits>
#include <vector>

namespace ixi
{

template <typename Command, typename Data, int Capacity = 256>
class AudioBridge
{
    static_assert (std::is_trivially_copyable_v<Command>, "commands are copied on the audio thread");

public:
    // ---- message thread ----
    bool send (const Command& c)
    {
        const auto w = fifo.write (1);
        if (w.blockSize1 > 0) cmds[(size_t) w.startIndex1] = c;
        else if (w.blockSize2 > 0) cmds[(size_t) w.startIndex2] = c;
        else return false;   // full: the audio thread is not running
        return true;
    }

    void publish (std::unique_ptr<Data> d)
    {
        auto e = std::make_unique<Entry>();
        e->data = std::move (d);
        e->generation = ++generation;
        pending.store (e.get(), std::memory_order_release);
        owned.push_back (std::move (e));
        collect();
    }

    // Frees objects older than the one the audio thread uses. While no audio runs nothing is taken:
    // keep only the newest few.
    void collect (int keepNewest = 3)
    {
        const auto* a = active.load (std::memory_order_acquire);
        const uint64_t keepFrom = a != nullptr ? a->generation : 0;
        const uint64_t newest = owned.empty() ? 0 : owned.back()->generation;
        owned.erase (std::remove_if (owned.begin(), owned.end(),
                                     [&] (const std::unique_ptr<Entry>& p)
                                     {
                                         if (p.get() == a || p.get() == pending.load (std::memory_order_acquire)) return false;
                                         return p->generation < keepFrom || p->generation + (uint64_t) keepNewest < newest;
                                     }),
                     owned.end());
    }

    const Data* latest() const { return owned.empty() ? nullptr : owned.back()->data.get(); }

    // ---- audio thread ----
    template <typename Fn> void drain (Fn&& fn)
    {
        const auto r = fifo.read (fifo.getNumReady());
        for (int i = 0; i < r.blockSize1; ++i) fn (cmds[(size_t) (r.startIndex1 + i)]);
        for (int i = 0; i < r.blockSize2; ++i) fn (cmds[(size_t) (r.startIndex2 + i)]);
    }

    // The newest published object if it is new since the last call, else nullptr. Valid until the next take().
    const Data* take()
    {
        auto* p = pending.load (std::memory_order_acquire);
        if (p == nullptr || p == active.load (std::memory_order_relaxed)) return nullptr;
        active.store (p, std::memory_order_release);
        return p->data.get();
    }

private:
    struct Entry { std::unique_ptr<Data> data; uint64_t generation = 0; };
    juce::AbstractFifo fifo { Capacity };
    std::array<Command, (size_t) Capacity> cmds {};
    std::atomic<Entry*> pending { nullptr };
    std::atomic<const Entry*> active { nullptr };
    std::vector<std::unique_ptr<Entry>> owned;
    uint64_t generation = 0;
};

} // namespace ixi
