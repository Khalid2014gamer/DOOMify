#pragma once
#include <JuceHeader.h>

class DoomifyAudioProcessor : public juce::AudioProcessor
{
public:
    DoomifyAudioProcessor();
    ~DoomifyAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 1.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    juce::AudioProcessorValueTreeState parameters;

private:
    float noiseState = 0.0f;
    float heldSample[2] { 0.0f, 0.0f };
    int holdCounter = 0;
    juce::Random random;
    juce::dsp::StateVariableTPTFilter<float> lowPass[2];
    juce::dsp::StateVariableTPTFilter<float> highPass[2];
    double currentSampleRate = 44100.0;
    int glitchCounter = 0;
    int glitchLength = 0;
    float glitchGain = 1.0f;
    float smoothedDrive = 1.0f;
    float smoothedMix = 1.0f;
    float smoothedOutput = 1.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DoomifyAudioProcessor)
};
