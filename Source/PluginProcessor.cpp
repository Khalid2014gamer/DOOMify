#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

namespace
{
    constexpr float pi = 3.14159265358979323846f;
    float clamp01(float x) { return juce::jlimit(0.0f, 1.0f, x); }
}

DoomifyAudioProcessor::DoomifyAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "DOOMIFY_STATE", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout DoomifyAudioProcessor::createParameterLayout()
{
    using APF = juce::AudioParameterFloat;
    using APR = juce::AudioParameterInt;
    using APC = juce::AudioParameterChoice;
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;

    p.push_back(std::make_unique<APC>("mode", "STYLE",
        juce::StringArray { "DOOMify", "ETERNALify", "DARKIFY", "DAISYFY" }, 0));
    p.push_back(std::make_unique<APF>("drive", "DRIVE",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.72f));
    p.push_back(std::make_unique<APF>("noise", "NOISE",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.35f));
    p.push_back(std::make_unique<APF>("glitch", "GLITCH",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.45f));
    p.push_back(std::make_unique<APF>("tone", "TONE",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.48f));
    p.push_back(std::make_unique<APF>("mix", "MIX",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 1.0f));
    p.push_back(std::make_unique<APF>("output", "OUTPUT",
        juce::NormalisableRange<float>(0.0f, 1.5f, 0.001f), 0.75f));
    return { p.begin(), p.end() };
}

void DoomifyAudioProcessor::prepareToPlay(double sampleRate, int)
{
    currentSampleRate = sampleRate;
    for (int ch = 0; ch < 2; ++ch)
    {
        lowPass[ch].reset();
        highPass[ch].reset();
        lowPass[ch].prepare({ sampleRate, 512, 1 });
        highPass[ch].prepare({ sampleRate, 512, 1 });
        lowPass[ch].setType(juce::dsp::StateVariableTPTFilterType::lowpass);
        highPass[ch].setType(juce::dsp::StateVariableTPTFilterType::highpass);
        lowPass[ch].setCutoffFrequency(12000.0f);
        highPass[ch].setCutoffFrequency(35.0f);
    }
    noiseState = 0.0f;
    holdCounter = 0;
    glitchCounter = 0;
    glitchLength = 0;
    glitchGain = 1.0f;
}

void DoomifyAudioProcessor::releaseResources() {}

void DoomifyAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = juce::jmin(2, buffer.getNumChannels());
    const int samples = buffer.getNumSamples();

    const int mode = (int) parameters.getRawParameterValue("mode")->load();
    const float drive = parameters.getRawParameterValue("drive")->load();
    const float noise = parameters.getRawParameterValue("noise")->load();
    const float glitch = parameters.getRawParameterValue("glitch")->load();
    const float tone = parameters.getRawParameterValue("tone")->load();
    const float mix = parameters.getRawParameterValue("mix")->load();
    const float output = parameters.getRawParameterValue("output")->load();

    // Each style has its own default character; the knobs still let you reshape it.
    float modeDrive = drive, modeNoise = noise, modeGlitch = glitch;
    float lowCut = 35.0f, highCut = 12000.0f, crush = 1.0f;
    switch (mode)
    {
        case 0: // DOOM 2016: glitchy, chainsaw-like edge
            modeDrive = juce::jmin(1.0f, drive * 1.12f);
            modeNoise = juce::jmin(1.0f, noise * 0.85f);
            modeGlitch = juce::jmin(1.0f, glitch * 1.25f);
            lowCut = 55.0f; highCut = 8500.0f; crush = 0.58f;
            break;
        case 1: // Eternal: heavier and noisier, less glitch
            modeDrive = juce::jmin(1.0f, drive * 1.28f);
            modeNoise = juce::jmin(1.0f, noise * 1.25f);
            modeGlitch = glitch * 0.25f;
            lowCut = 45.0f; highCut = 10500.0f; crush = 0.72f;
            break;
        case 2: // Dark Ages: sustained, dense texture
            modeDrive = juce::jmin(1.0f, drive * 1.18f);
            modeNoise = juce::jmin(1.0f, noise * 0.95f);
            modeGlitch = glitch * 0.08f;
            lowCut = 65.0f; highCut = 7200.0f; crush = 0.88f;
            break;
        case 3: // Classic Doom: groovy, crunchy, sparse effects
            modeDrive = juce::jmin(1.0f, drive * 0.92f);
            modeNoise = noise * 0.10f;
            modeGlitch = glitch * 0.04f;
            lowCut = 80.0f; highCut = 9500.0f; crush = 0.82f;
            break;
    }

    const float driveAmount = 1.0f + modeDrive * 18.0f;
    const float noiseAmount = modeNoise * (mode == 1 ? 0.16f : 0.12f);
    const int holdEvery = juce::jmax(1, (int) (1.0f + (1.0f - crush) * 22.0f));
    const float toneHz = 900.0f + tone * 10500.0f;

    for (int ch = 0; ch < channels; ++ch)
    {
        auto* data = buffer.getWritePointer(ch);
        highPass[ch].setCutoffFrequency(lowCut);
        lowPass[ch].setCutoffFrequency(juce::jlimit(1500.0f, 18000.0f, toneHz * (highCut / 9000.0f)));

        for (int i = 0; i < samples; ++i)
        {
            const float dry = data[i];
            float x = highPass[ch].processSample(0, dry);

            // Saturation / amp-like clipping.
            const float driven = std::tanh(x * driveAmount) / std::tanh(driveAmount);
            x = driven;

            // Sample-rate reduction for a rough, gritty digital edge.
            if (holdCounter == 0)
                heldSample[ch] = x;
            x = heldSample[ch];
            if (ch == channels - 1)
            {
                ++holdCounter;
                if (holdCounter >= holdEvery) holdCounter = 0;
            }

            // A subtle moving industrial noise layer, kept in the background.
            const float white = random.nextFloat() * 2.0f - 1.0f;
            noiseState = noiseState * 0.91f + white * 0.09f;
            float noiseSample = noiseState * noiseAmount;
            if (mode == 0)
                noiseSample += (random.nextFloat() * 2.0f - 1.0f) * noiseAmount * 0.18f;
            x += noiseSample;

            // Short rhythmic stutter bursts. Strongest in DOOMify.
            if (modeGlitch > 0.001f)
            {
                if (glitchCounter <= 0)
                {
                    const int interval = juce::jmax(900, (int)(currentSampleRate * (0.42f + (1.0f - modeGlitch) * 1.2f)));
                    glitchCounter = interval;
                    if (random.nextFloat() < modeGlitch * 0.34f)
                    {
                        glitchLength = juce::jmax(20, (int)(currentSampleRate * (0.008f + modeGlitch * 0.025f)));
                        glitchGain = random.nextFloat() < 0.5f ? 0.0f : 0.28f;
                    }
                }
                if (glitchLength > 0)
                {
                    x *= glitchGain;
                    --glitchLength;
                }
                if (ch == channels - 1) --glitchCounter;
            }

            x = lowPass[ch].processSample(0,x);

            // Gentle asymmetric bite gives a more amp-like edge.
            x = std::tanh(x * (1.0f + modeDrive * 3.0f));
            const float wet = x * output * 1.8f;
            data[i] = dry * (1.0f - mix) + wet * mix;
        }
    }

    // Mono tracks are handled without touching a nonexistent second channel.
    for (int ch = channels; ch < buffer.getNumChannels(); ++ch)
        buffer.clear(ch, 0, samples);
}

juce::AudioProcessorEditor* DoomifyAudioProcessor::createEditor()
{
    return new DoomifyAudioProcessorEditor(*this);
}

void DoomifyAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void DoomifyAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new DoomifyAudioProcessor();
}
