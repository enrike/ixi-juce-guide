// ixi template (from Lauki) — button that needs a second click within 3 s ("Sure?") before it acts.
// Used by "delete all samples", "new session" and "reset to default" in every app.
// Lauki styles it through its LookAndFeel (setBtnStyle); this copy only swaps the colours, adapt as needed.
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace ixi
{

class ConfirmButton : public juce::TextButton, private juce::Timer
{
public:
    explicit ConfirmButton (const juce::String& label, const juce::String& armedLabel = "Sure?")
        : juce::TextButton (label), idleText (label), sureText (armedLabel)
    {
        juce::TextButton::onClick = [this]
        {
            if (! armed)
            {
                armed = true;
                setButtonText (sureText);
                setColour (juce::TextButton::buttonColourId, armedColour);
                setColour (juce::TextButton::textColourOffId, juce::Colours::white);
                startTimer (3000);
                return;
            }
            disarm();
            if (onConfirm) onConfirm();
        };
    }

    std::function<void()> onConfirm;           // runs on the second click
    juce::Colour armedColour { 0xffe11d48 };   // same red as the web version (.btn.armed)
    bool isArmed() const noexcept { return armed; }

    void disarm()
    {
        stopTimer();
        armed = false;
        setButtonText (idleText);
        removeColour (juce::TextButton::buttonColourId);
        removeColour (juce::TextButton::textColourOffId);
    }

private:
    void timerCallback() override { disarm(); }

    juce::String idleText, sureText;
    bool armed = false;
};

} // namespace ixi
