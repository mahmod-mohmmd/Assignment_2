#pragma once
#include <JuceHeader.h>
class AudioPlayer {
public:
	AudioPlayer();
	~AudioPlayer();

	//Audio functions
	void prepareToPlay(int samplesPerBlock, double sampleRate);
	void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill);
	void releaseResources();

	// Playback control
	bool loadFile(const juce::File& file);
	void play();
	void stop();
	void setGain(float gain);
	void setPosition(double position);
	double getPosition() const;
	double getLength() const;
private:
	juce::AudioFormatManager formatManager;
	std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
	juce::AudioTransportSource transportSource;
};