#include "PluginEditor.h"

DoomifyAudioProcessorEditor::DoomifyAudioProcessorEditor(DoomifyAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(640, 430);

    title.setText("DOOMIFY", juce::dontSendNotification);
    title.setFont(juce::Font(juce::FontOptions(38.0f, juce::Font::bold)));
    title.setColour(juce::Label::textColourId, juce::Colour(0xffff4b32));
    title.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(title);

    subtitle.setText("TURN YOUR MELODY INTO METAL", juce::dontSendNotification);
    subtitle.setFont(juce::Font(juce::FontOptions(12.0f, juce::Font::bold)));
    subtitle.setColour(juce::Label::textColourId, juce::Colour(0xffb7aaa2));
    subtitle.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(subtitle);

    style.addItem("DOOMify  |  2016 industrial", 1);
    style.addItem("ETERNALify  |  heavy noise", 2);
    style.addItem("DARKIFY  |  continuous metal", 3);
    style.addItem("DAISYFY  |  classic groove", 4);
    addAndMakeVisible(style);
    style.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff25201f));
    style.setColour(juce::ComboBox::textColourId, juce::Colours::white);
    style.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff713126));
    styleLabel.setText("SELECT YOUR DOOM ERA", juce::dontSendNotification);
    styleLabel.setColour(juce::Label::textColourId, juce::Colour(0xffd8c8bd));
    styleLabel.setFont(juce::Font(juce::FontOptions(13.0f, juce::Font::bold)));
    styleLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(styleLabel);
    styleAttachment = std::make_unique<ComboAttachment>(processor.parameters, "mode", style);

    setupSlider(drive, title, "DRIVE");
    setupSlider(noise, title, "NOISE");
    setupSlider(glitch, title, "GLITCH");
    setupSlider(tone, title, "TONE");
    setupSlider(mix, title, "MIX");
    setupSlider(output, title, "OUTPUT");

    driveAttachment = std::make_unique<SliderAttachment>(processor.parameters, "drive", drive);
    noiseAttachment = std::make_unique<SliderAttachment>(processor.parameters, "noise", noise);
    glitchAttachment = std::make_unique<SliderAttachment>(processor.parameters, "glitch", glitch);
    toneAttachment = std::make_unique<SliderAttachment>(processor.parameters, "tone", tone);
    mixAttachment = std::make_unique<SliderAttachment>(processor.parameters, "mix", mix);
    outputAttachment = std::make_unique<SliderAttachment>(processor.parameters, "output", output);
}

void DoomifyAudioProcessorEditor::setupSlider(juce::Slider& s, juce::Label&, const juce::String& name)
{
    addAndMakeVisible(s);
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 72, 20);
    s.setName(name);
    s.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffff4b32));
    s.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff51433e));
    s.setColour(juce::Slider::thumbColourId, juce::Colour(0xffffb08b));
    s.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    s.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff51433e));
}

void DoomifyAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff100e0e));
    g.setColour(juce::Colour(0xff261b19));
    g.fillRoundedRectangle(18.0f, 18.0f, 604.0f, 394.0f, 12.0f);
    g.setColour(juce::Colour(0xff6f2c22));
    g.drawRoundedRectangle(18.0f, 18.0f, 604.0f, 394.0f, 12.0f, 1.5f);
    g.setColour(juce::Colour(0xffff4b32));
    g.fillRect(38.0f, 106.0f, 564.0f, 2.0f);
    g.setColour(juce::Colour(0xffb7aaa2));
    g.setFont(11.0f);
    g.drawFittedText("AUDIO EFFECT  •  REAL-TIME PROCESSING", 30, 386, 580, 18,
                      juce::Justification::centred, 1);
}

void DoomifyAudioProcessorEditor::resized()
{
    title.setBounds(35, 28, 570, 48);
    subtitle.setBounds(35, 73, 570, 22);
    styleLabel.setBounds(50, 119, 540, 22);
    style.setBounds(50, 145, 540, 34);

    const int top = 205;
    const int w = 170;
    const int h = 82;
    drive.setBounds(55, top, w, h);
    noise.setBounds(235, top, w, h);
    glitch.setBounds(415, top, w, h);
    tone.setBounds(55, top + 105, w, h);
    mix.setBounds(235, top + 105, w, h);
    output.setBounds(415, top + 105, w, h);

    // JUCE slider names are shown above each control by the editor.
}
