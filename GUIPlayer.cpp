#include "GUIPlayer.h"

GUIPlayer::GUIPlayer() {
	//add buttons
	for (auto* btn : { &loadButton , &restartButton ,&stopButton }) {
		btn->addListener(this);
		addAndMakeVisible(btn);
	}

	//volume slider 
	volumeSlider.setRange(0.0, 1.0, 0.01);
	volumeSlider.setValue(0.5);
	volumeSlider.addListener(this);
	addAndMakeVisible(volumeSlider);
}

GUIPlarer::~GUIPlayer() {

}
void GUIPlayer::resized() {
	int y = 20;
	loadButton.setBounds(20, y, 100, 40);
	restartButton.setBounds(140, y, 80, 40);
	stopButton.setBounds(240, y, 80, 40);
	volumeSlider.setBounds(20, 100, getWidth - 40, 30);
}

void GUIPlayer::buttonClicked(juce::Button* button) {

	if (button == &loadButton) {
		loadFile();
	}
	else if (button == &restartButton) {
		AudioPlayer.play();
	}
	else if (button == &stopButton) {
		AudioPlayer.stop();
	}
}

void GUIPlayer::sliderValueChanged(juce::Slider* slider) {

	if (slider == &volumeSlider) {
		AudioPlayer.gitGain((float)slider->getValue());
	}
}

void GUIPlayer::loadFile() {

	fileChooser = std::make_unique<juce::FileChooser>(
		"Select an audio file...",
		juce::File{},
		".wav;.mp3");

	fileChooser->launchAsync(
		juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
		[this](const juce::FileChooser& fc) {
			auto file = fc.getResult();
			if (file.existsAsFile()) {
				AudioPlayer.loadFile(file);
				AudioPlayer.play();
			}
		})
}

void GUIPlayer::prepareToPlay(int samplesPerBlockExpected, double sampleRate) {
	AudioPlayer.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void GUIPlayer::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) {
	AudioPlayer.getNextAudioBlock(bufferToFill);
}

void GUIPlayer::releaseResources() {
	AudioPlayer.releaseResources;
}