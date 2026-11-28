
#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class DMCGKeyFinderAudioProcessorEditor
    : public juce::AudioProcessorEditor,
      private juce::Timer
{
public:
    explicit DMCGKeyFinderAudioProcessorEditor(
        DMCGKeyFinderAudioProcessor&);

    ~DMCGKeyFinderAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    DMCGKeyFinderAudioProcessor& audioProcessor;

    juce::Label titleLabel;
    juce::Label keyLabel;
    juce::Label scaleLabel;
    juce::Label bpmLabel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(
        DMCGKeyFinderAudioProcessorEditor)
};
