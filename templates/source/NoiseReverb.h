// SPDX-License-Identifier: GPL-3.0-or-later
// ixi audio template (from SonicPen) — a cheap, zero-latency convolution reverb with a seeded noise
// impulse (the same every run, like the web versions' ConvolverNode with a generated IR).
// NonUniform partitions: the head is convolved directly (no latency), the tail in big FFT blocks, so a
// 3.4 s tail stays cheap even when the host sends 32-sample blocks (uniform partitions cost several
// times more there). Call prepare() off the audio thread; process() adds nothing to the dry signal.
#pragma once

#include <juce_dsp/juce_dsp.h>

namespace ixi
{

class NoiseReverb
{
public:
    static juce::AudioBuffer<float> makeImpulse (double sampleRate, double seconds, int seed = 0x50e1c)
    {
        const int n = juce::jmax (1, (int) (sampleRate * seconds));
        juce::AudioBuffer<float> b (2, n);
        juce::Random rng (seed);
        const double fadeIn = sampleRate * 0.012;
        for (int c = 0; c < 2; ++c)
        {
            float* d = b.getWritePointer (c);
            float lp = 0;
            for (int i = 0; i < n; ++i)
            {
                const float t = (float) i / (float) n;
                lp += (rng.nextFloat() * 2 - 1 - lp) * (0.9f - 0.7f * t);   // darker as it decays
                d[i] = lp * std::pow (1 - t, 2.2f) * (i < fadeIn ? (float) (i / fadeIn) : 1.0f);
            }
        }
        return b;
    }

    void prepare (double sampleRate, int maxBlock, double seconds = 3.4)
    {
        conv.prepare ({ sampleRate, (juce::uint32) juce::jmax (1, maxBlock), 2 });
        conv.loadImpulseResponse (makeImpulse (sampleRate, seconds), sampleRate, juce::dsp::Convolution::Stereo::yes,
                                  juce::dsp::Convolution::Trim::no, juce::dsp::Convolution::Normalise::yes);
    }

    void reset() { conv.reset(); }

    // In-place: replaces the (stereo) block with the wet signal. Send a copy of the dry signal.
    void process (juce::dsp::AudioBlock<float> block)
    {
        conv.process (juce::dsp::ProcessContextReplacing<float> (block));
    }

private:
    juce::dsp::Convolution conv { juce::dsp::Convolution::NonUniform { 512 } };
};

} // namespace ixi
