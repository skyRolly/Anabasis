// Adapted from worklogs/juce905-review/session_probe.cpp for exact raw audio comparison.
#include "PluginProcessor.h"
#include <array>
#include <bit>
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstdlib>

// getValue() below records normalized 0..1 parameter bits. The byte-identical
// state re-save is a separate serialization check; this listing does not
// independently measure restored unnormalized values.
static void describe (AnabasisAudioProcessor& processor, std::FILE* raw)
{
    for (int slot = 0; slot != 2; ++slot)
    {
        processor.switchToSlot (slot);
        std::printf ("slot=%d name=%s dirty=%d\n", slot,
                     processor.currentPresetName().toRawUTF8(), processor.presetDirty());
        for (auto* parameter : processor.getParameters())
            if (auto* ranged = dynamic_cast<juce::RangedAudioParameter*> (parameter))
                std::printf ("%s=%08x\n", ranged->paramID.toRawUTF8(),
                             std::bit_cast<std::uint32_t> (ranged->getValue()));
        for (const double rate : { 44100.0, 48000.0, 96000.0 })
        {
            processor.setNonRealtime (true);
            processor.setRateAndBufferSizeDetails (rate, 256);
            processor.prepareToPlay (rate, 256);
            juce::AudioBuffer<float> audio (2, 256);
            juce::MidiBuffer midi;
            std::uint64_t hash = 14695981039346656037ULL;
            for (int block = 0; block != 150; ++block)
            {
                for (int channel = 0; channel != 2; ++channel)
                    for (int sample = 0; sample != 256; ++sample)
                        audio.setSample (channel, sample,
                            0.4f * (float) std::sin ((double) (block * 256 + sample)
                                                     * (channel == 0 ? 0.03 : 0.047)));
                processor.processBlock (audio, midi);
                for (int channel = 0; channel != 2; ++channel)
                    for (int sample = 0; sample != 256; ++sample)
                    {
                        const auto bytes = std::bit_cast<std::array<unsigned char, 4>> (
                            audio.getSample (channel, sample));
                        if (std::fwrite (bytes.data(), 1, bytes.size(), raw) != bytes.size())
                            std::abort();
                        for (unsigned char byte : bytes)
                            hash = (hash ^ byte) * 1099511628211ULL;
                    }
            }
            std::printf ("render %.0f latency=%d hash=%016llx\n", rate,
                         processor.getLatencySamples(), (unsigned long long) hash);
            processor.releaseResources();
        }
    }
}

int main (int argc, char** argv)
{
    if (argc != 4)
        return 2;
    juce::ScopedJuceInitialiser_GUI initialiser;
    const juce::String mode (argv[1]);
    const juce::File file (argv[2]);
    AnabasisAudioProcessor processor;
    juce::MemoryBlock state;
    if (mode == "write")
    {
        processor.applyFactoryPreset (4);
        processor.copySlotToOther();
        processor.switchToSlot (1);
        processor.applyFactoryPreset (8);
        {
            MacroEngine::ScopedRestore restore (processor.getMacroEngine());
            int index = 0;
            for (auto* parameter : processor.getParameters())
                parameter->setValueNotifyingHost ((float) (++index % 11) / 11.0f);
            processor.apvts.getParameter (pid::bypass)->setValueNotifyingHost (0.0f);
            processor.apvts.getParameter (pid::freeze)->setValueNotifyingHost (0.0f);
        }
        auto& internal = processor.internalState.state();
        internal.setProperty (iid::oversample, 2, nullptr);
        internal.setProperty (iid::osPhase, 1, nullptr);
        internal.setProperty (iid::uiScale, 125, nullptr);
        internal.setProperty (iid::ceilingLock, true, nullptr);
        internal.setProperty (iid::tooltipsOn, true, nullptr);
        processor.getStateInformation (state);
        // Exercise XML-special and Unicode metadata through the real reader.
        auto xml = juce::AudioProcessor::getXmlFromBinary (state.getData(), (int) state.getSize());
        auto* slots = xml->getChildByName ("AB");
        for (auto* slot : slots->getChildIterator())
            slot->setAttribute ("presetName", juce::String::fromUTF8 ("\xe5\x8d\x87\xe7\xba\xa7 & <Recall> \"A/B\""));
        juce::AudioProcessor::copyXmlToBinary (*xml, state);
        processor.setStateInformation (state.getData(), (int) state.getSize());
        processor.getStateInformation (state);
        if (! file.replaceWithData (state.getData(), state.getSize()))
            return 3;
    }
    else if (mode == "read")
    {
        if (! file.loadFileAsData (state))
            return 4;
        processor.setStateInformation (state.getData(), (int) state.getSize());
        juce::MemoryBlock resaved;
        processor.getStateInformation (resaved);
        if (! file.getSiblingFile (file.getFileName() + ".resaved").replaceWithData (
                resaved.getData(), resaved.getSize()))
            return 5;
        std::printf ("resaved-identical=%d size=%zu\n", state == resaved, resaved.getSize());
        if (state != resaved)
            return 6;
    }
    else
        return 7;
    auto* raw = std::fopen (argv[3], "wb");
    if (raw == nullptr)
        return 8;
    describe (processor, raw);
    return std::fclose (raw) == 0 ? 0 : 9;
}
