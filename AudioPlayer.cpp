#include "AudioPlayer.h"

AudioPlayer::AudioPlayer() {
	formatManger.registerBasicFormats();
}
AudioPlayer::~AudioPlayer() {
	releaseResources();
}

void AudioPlayer::prepareToPlay(int samplesPerBlockExpected, double sampleRate) {
	transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void AudioPlayer::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) {
	transportSource.getNextAudioBlock(bufferToFill);
}

void AudioPlayer::releaseResources() {
	transportSource.releaseResources();
}

bool AudioPlayer::loadFile(const juce::File& file) {
	transportSource.stop();
	transportSource.setSource(nullptr);
	readerSource.reset();

	if (auto* reader = formatManager.createReaderFor(file)) {
		readerSource.reset(new juce::AudioFormatReaderSource(reader, true));
		transportSource.setSource(readerSource.get(), 0, nullptr, reader->sampleRate);
		return true;
	}
	return false;
}

void AudioPlayer::play() {
	transportSource.start();
}

void AudioPlayer::stop() {
	transportSource.stop();
	transportSource.setPosition(0.0);
}
void AudioPlayer::setGain(float gain) {
	transportSource.setGain(gain);
}
void AudioPlayer::setPosition(double position) {
	transportSource.setPosition(position);
}

double AudioPlayer::getPosition() const {
	return transportSource.getCurrentPosition();
}

double AudioPlayer::getLength()const {
	if (readerSource != nullptr)
		return readerSource->getTotalLength() / readerSource->getAudioFormatReader()->sampleRate;
	return 0.0;
}
