#pragma once

#include <JuceHeader.h>

class NoRightClickMidiKeyboardComponent : public juce::MidiKeyboardComponent
{
public:
    using juce::MidiKeyboardComponent::MidiKeyboardComponent;

    void mouseDown (const juce::MouseEvent& e) override
    {
        if (e.mods.isRightButtonDown())
            return;

        juce::MidiKeyboardComponent::mouseDown (e);
    }

    void mouseUp (const juce::MouseEvent& e) override
    {
        if (e.mods.isRightButtonDown())
            return;

        juce::MidiKeyboardComponent::mouseUp (e);
    }
};
