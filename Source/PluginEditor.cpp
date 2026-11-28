
#include "PluginEditor.h"

DMCGKeyFinderAudioProcessorEditor::
DMCGKeyFinderAudioProcessorEditor(
    DMCGKeyFinderAudioProcessor& p)
    : AudioProcessorEditor(&p),
      audioProcessor(p)
{
    setSize(500, 350);

    titleLabel.setText("DMCG KEYFINDER",
                       juce::dontSendNotification);
    titleLabel.setFont(juce::Font(25.0f, juce::Font::bold));
    titleLabel.setColour(
        juce::Label::textColourId,
        juce::Colour(0xff70aaff));
    titleLabel.setJustificationType(
        juce::Justification::centred);

    keyLabel.setText("--",
                     juce::dontSendNotification);
    keyLabel.setFont(juce::Font(54.0f, juce::Font::bold));
    keyLabel.setColour(
        juce::Label::textColourId,
        juce::Colours::white);
    keyLabel.setJustificationType(
        juce::Justification::centred);

    scaleLabel.setText("Waiting for audio...",
                       juce::dontSendNotification);
    scaleLabel.setFont(juce::Font(20.0f));
    scaleLabel.setColour(
        juce::Label::textColourId,
        juce::Colour(0xff70aaff));
    scaleLabel.setJustificationType(
        juce::Justification::centred);

    bpmLabel.setText("BPM: --",
                     juce::dontSendNotification);
    bpmLabel.setFont(juce::Font(22.0f));
    bpmLabel.setColour(
        juce::Label::textColourId,
        juce::Colours::white);
    bpmLabel.setJustificationType(
        juce::Justification::centred);

    addAndMakeVisible(titleLabel);
    addAndMakeVisible(keyLabel);
    addAndMakeVisible(scaleLabel);
    addAndMakeVisible(bpmLabel);

    startTimerHz(5);
}

DMCGKeyFinderAudioProcessorEditor::~
DMCGKeyFinderAudioProcessorEditor()
{
    stopTimer();
}

void DMCGKeyFinderAudioProcessorEditor::paint(
    juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff202833));

    g.setColour(juce::Colour(0xff34465c));
    g.fillRoundedRectangle(
        20.0f, 85.0f, 460.0f, 230.0f, 14.0f);

    g.setColour(juce::Colour(0xff579be8));
    g.fillRoundedRectangle(
        20.0f, 85.0f, 460.0f, 5.0f, 2.0f);

    g.setColour(juce::Colour(0xff91b9e9));
    g.setFont(13.0f);

    g.drawText(
    "AUTOMATIC KEY & BPM ANALYSIS",
    30, 295, 440, 20,
    juce::Justification::centred,
    false);
}

void DMCGKeyFinderAudioProcessorEditor::resized()
{
    titleLabel.setBounds(20, 15, 460, 55);
    keyLabel.setBounds(40, 105, 420, 85);
    scaleLabel.setBounds(40, 190, 420, 40);
    bpmLabel.setBounds(40, 240, 420, 40);
}

void DMCGKeyFinderAudioProcessorEditor::timerCallback()
{
    keyLabel.setText(
        audioProcessor.getDetectedKey(),
        juce::dontSendNotification);

    scaleLabel.setText(
        audioProcessor.getDetectedScale(),
        juce::dontSendNotification);

    double bpm = audioProcessor.getDetectedBPM();

    bpmLabel.setText(
        bpm > 0.0
            ? "BPM: " + juce::String(bpm, 1)
            : "BPM: Analyzing...",
        juce::dontSendNotification);
}
