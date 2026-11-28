
#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

DMCGKeyFinderAudioProcessor::DMCGKeyFinderAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
}

DMCGKeyFinderAudioProcessor::~DMCGKeyFinderAudioProcessor() {}

void DMCGKeyFinderAudioProcessor::prepareToPlay(
    double sampleRate, int)
{
    currentSampleRate = sampleRate;
    analysisBuffer.setSize(1, 8192);
    analysisBuffer.clear();
}

void DMCGKeyFinderAudioProcessor::releaseResources() {}

bool DMCGKeyFinderAudioProcessor::isBusesLayoutSupported(
    const BusesLayout& layouts) const
{
    return layouts.getMainInputChannelSet()
        == layouts.getMainOutputChannelSet();
}

void DMCGKeyFinderAudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    midiMessages.clear();

    const int samples = buffer.getNumSamples();
    const int channels = buffer.getNumChannels();

    if (channels == 0 || analysisBuffer.getNumSamples() != 8192)
        return;

    if (samples >= 8192)
    {
        for (int i = 0; i < 8192; ++i)
        {
            float value = 0.0f;

            for (int ch = 0; ch < channels; ++ch)
                value += buffer.getSample(ch, samples - 8192 + i);

            analysisBuffer.setSample(0, i, value / channels);
        }
    }
    else
    {
        analysisBuffer.copyFrom(
            0, 0, analysisBuffer, 0, samples, 8192 - samples);

        for (int i = 0; i < samples; ++i)
        {
            float value = 0.0f;

            for (int ch = 0; ch < channels; ++ch)
                value += buffer.getSample(ch, i);

            analysisBuffer.setSample(
                0, 8192 - samples + i, value / channels);
        }
    }

    analyzeAudio();
}

void DMCGKeyFinderAudioProcessor::analyzeAudio()
{
    constexpr int fftOrder = 13;
    constexpr int fftSize = 1 << fftOrder;

    juce::dsp::FFT fft(fftOrder);

    float fftData[fftSize * 2] = {};

    for (int i = 0; i < fftSize; ++i)
    {
        const float window = 0.5f - 0.5f *
            std::cos(2.0f * juce::MathConstants<float>::pi
            * i / (fftSize - 1));

        fftData[i] = analysisBuffer.getSample(0, i) * window;
    }

    fft.performFrequencyOnlyForwardTransform(fftData);

    double pitches[12] = {};

    for (int bin = 2; bin < fftSize / 2; ++bin)
    {
        const double frequency =
            bin * currentSampleRate / fftSize;

        if (frequency < 40.0 || frequency > 5000.0)
            continue;

        const int note = static_cast<int>(std::round(
            69.0 + 12.0 * std::log2(frequency / 440.0)));

        pitches[note % 12] += fftData[bin];
    }

    const double major[12] =
        {6.35, 2.23, 3.48, 2.33, 4.38, 4.09,
         2.52, 5.19, 2.39, 3.66, 2.29, 2.88};

    const double minor[12] =
        {6.33, 2.68, 3.52, 5.38, 2.60, 3.53,
         2.54, 4.75, 3.98, 2.69, 3.34, 3.17};

    const char* notes[12] =
        {"C", "C#", "D", "D#", "E", "F",
         "F#", "G", "G#", "A", "A#", "B"};

    double bestScore = -1.0;
    int bestRoot = 0;
    bool isMinor = false;

    for (int root = 0; root < 12; ++root)
    {
        for (int mode = 0; mode < 2; ++mode)
        {
            double score = 0.0;

            for (int i = 0; i < 12; ++i)
            {
                const int index = (i + root) % 12;

                score += pitches[index] *
                    (mode == 0 ? major[i] : minor[i]);
            }

            if (score > bestScore)
            {
                bestScore = score;
                bestRoot = root;
                isMinor = (mode == 1);
            }
        }
    }

    const juce::ScopedLock lock(analysisLock);

    detectedKey = notes[bestRoot];
    detectedScale = isMinor ? "Minor" : "Major";
}

juce::String DMCGKeyFinderAudioProcessor::getDetectedKey()
{
    const juce::ScopedLock lock(analysisLock);
    return detectedKey;
}

juce::String DMCGKeyFinderAudioProcessor::getDetectedScale()
{
    const juce::ScopedLock lock(analysisLock);
    return detectedScale;
}

double DMCGKeyFinderAudioProcessor::getDetectedBPM()
{
    const juce::ScopedLock lock(analysisLock);
    return detectedBPM;
}

const juce::String DMCGKeyFinderAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool DMCGKeyFinderAudioProcessor::acceptsMidi() const { return false; }
bool DMCGKeyFinderAudioProcessor::producesMidi() const { return false; }
bool DMCGKeyFinderAudioProcessor::isMidiEffect() const { return false; }

double DMCGKeyFinderAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int DMCGKeyFinderAudioProcessor::getNumPrograms() { return 1; }
int DMCGKeyFinderAudioProcessor::getCurrentProgram() { return 0; }
void DMCGKeyFinderAudioProcessor::setCurrentProgram(int) {}

const juce::String
DMCGKeyFinderAudioProcessor::getProgramName(int)
{
    return {};
}

void DMCGKeyFinderAudioProcessor::changeProgramName(
    int, const juce::String&) {}

void DMCGKeyFinderAudioProcessor::getStateInformation(
    juce::MemoryBlock&) {}

void DMCGKeyFinderAudioProcessor::setStateInformation(
    const void*, int) {}

juce::AudioProcessorEditor*
DMCGKeyFinderAudioProcessor::createEditor()
{
    return new DMCGKeyFinderAudioProcessorEditor(*this);
}

bool DMCGKeyFinderAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new DMCGKeyFinderAudioProcessor();
}
