#include <juce_audio_devices/juce_audio_devices.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <fstream>
#include <iostream>

class SamplerCore : public juce::AudioIODeviceCallback, public juce::MidiInputCallback
{
public:
	SamplerCore()
	{
		// Synth-Stimmen vorbereiten
		synth.clearVoices();
		for (int i = 0; i < 32; ++i)
		synth.addVoice(new juce::SamplerVoice());

		//2. Audio-Settings
		juce::AudioDeviceManager::AudioDeviceSetup setup;
		setup.outputDeviceName = ""; // Leer = Standard ALSA -> hw:0)
		setup.bufferSize = 32;
		setup.sampleRate = 48000;

		deviceManager.initialise(0, 2, nullptr, true, "", &setup);
		deviceManager.addAudioCallback(this);

		// 3. Auto-Connect ALL ALSA MIDI Inputs
		auto midiInputs = juce::MidiInput::getAvailableDevices();
		for (auto& input : midiInputs)
		{
		 deviceManager.setMidiInputDeviceEnabled(input.identifier, true);
		deviceManager.addMidiInputDeviceCallback(input.identifier, this);
		std::cout <<"[MIDI] Auto-connected to:" << input.name.toStdString() << std::endl;
		}
	}

	// Dekonstruktor
	~SamplerCore() override
	{
		deviceManager.removeAudioCallback(this);
		deviceManager.closeAudioDevice();
	}

	// --- MIDI CALLBACK ---
	void handleIncomingMidiMessage(juce::MidiInput*, const juce::MidiMessage& message) override
	{
		if (message.isNoteOn())
		{
			lastNote = message.getNoteNumber();
			lastVelocity = message.getVelocity();
			std::cout << ">> [MIDI EVENT] Note on: " << lastNote <<" | Velocity: " << lastVelocity << std::endl;
			synth.noteOn(1, lastNote, message.getFloatVelocity());
		}
		else if (message.isNoteOff())
		{
			synth.noteOff(1, message.getNoteNumber(), message.getFloatVelocity(), true);
		}
	}
	// --- AUDIO ALSA CALLBACK ---
	void audioDeviceIOCallbackWithContext(const float* const* , int, 
						float* const* outputChannelData, int numOutputChannels,
						int numSamples, const juce::AudioIODeviceCallbackContext&) override
	{	
		juce::AudioBuffer<float> buffer(outputChannelData, numOutputChannels, numSamples);
		buffer.clear();

		juce::MidiBuffer midiBuffer;
		synth.renderNextBlock(buffer, midiBuffer, 0, numSamples);
	}

	void audioDeviceAboutToStart(juce::AudioIODevice*) override {}
	void audioDeviceStopped() override  {}

	// SYSTEM STATS (PI 5)
	void printSystemStats()
	{
		std::ifstream tempFile("/sys/class/thermal/thermal_zone0/temp");
		int rawTemp = 0;
		if (tempFile >> rawTemp)
		{
			float tempC = rawTemp / 1000.0f;
			std::cout << "[STATS] CPU Temp: " << tempC << " °C | Last MIDI Note: "
				<< (lastNote != -1 ? std::to_string(lastNote) : "None") << std::endl;

		}
	}
private:
	juce::AudioDeviceManager deviceManager;
	juce::Synthesiser synth;
	int lastNote = -1;
	int lastVelocity = 0;
};

int main (int argc, char* argv[])
{
	juce::ScopedJuceInitialiser_GUI guiInit;

	std::cout << "=== PI 5 ALSA Sampler Booting ===" << std::endl;
	SamplerCore sampler;

	// Hauptschleife: Runs the program and gives System-Stats
	while (true)
	{
		juce::Thread::sleep(2000);
		sampler.printSystemStats();
	}
	return 0;
}
