// ixi template (from Lauki) — hold the message thread still while a host thread touches UI-side state.
//
// Why: JUCE's LV2 wrapper on Linux runs its own message thread, so getStateInformation /
// setStateInformation / the destructor are called from the host thread while our message thread may be
// running timers or callAsync work on the same model. Posting the work with callAsync (as Lauki did
// first) raced with the next host call and corrupted the heap ("malloc(): unaligned tcache chunk",
// LV2 host test failing ~1 run in 12). Taking a MessageManagerLock fixed it (0/30).
//
// Usage in the processor:
//   ixi::MessageThreadLock destructionLock;   // declare it FIRST among the members (destroyed last)
//   ~Processor() override { destructionLock.acquireIfNeeded(); ... }
//   void getStateInformation (MemoryBlock& d) override { ixi::MessageThreadLock mt; mt.acquireIfNeeded(); ... }
//   void setStateInformation (const void* p, int n) override { /* parse first */ ixi::MessageThreadLock mt; mt.acquireIfNeeded(); ... }
#pragma once

#include <juce_events/juce_events.h>

namespace ixi
{

struct MessageThreadLock
{
    std::unique_ptr<juce::MessageManagerLock> lock;

    // No-op on the message thread (Standalone, most VST3 hosts) or when there is no MessageManager
    void acquireIfNeeded()
    {
        auto* mm = juce::MessageManager::getInstanceWithoutCreating();
        if (lock == nullptr && mm != nullptr && ! mm->isThisTheMessageThread())
            lock = std::make_unique<juce::MessageManagerLock>();
    }
};

} // namespace ixi
