#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class DoomifyAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit DoomifyAudioProcessorEditor(DoomifyAudioProcessor&);
    ~DoomifyAudioProcessorEditor() override = default;
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    DoomifyAudioProcessor& processor;
    juce::ComboBox style;
    juce::Label styleLabel;
    juce::Slider drive, noise, glitch, tone, mix, output;
    juce::Label title, subtitle;
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    std::unique_ptr<ComboAttachment> styleAttachment;
    std::unique_ptr<SliderAttachment> driveAttachment, noiseAttachment, glitchAttachment,
        toneAttachment, mixAttachment, outputAttachment;

    void setupSlider(juce::Slider&, juce::Label&, const juce::String&);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DoomifyAudioProcessorEditor)
};
