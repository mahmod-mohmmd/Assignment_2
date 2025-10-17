#pragma once
#include <JuceHeader.h>
#include"AudioPlayer.h"

class GUIPlayer :public juce:::Component,
	   public juce::Button::Listener,
	   public juce::Slider::Listener
{
public:
	GUIPlayer();
	~GUIPlayer();
    void resized() override;
    void buttonClicked(juce::Button* button) override;
    void sliderValueChanged(juce::Slider* slider) override;
    // Audio functions to be called by MainComponent
    void prepareToPlay(int samplesPerBlockExpected, double  sampleRate);
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill);
    void releaseResources();
private:
  AudioPlayer AudioPlayer;
  //GUI element
  juce::TextButton loadButton{ "Load File" };
  juce::TextButton restartButton{ "Restart" };
  juce::TextButton stopButton{ "Stop" };
  juce::Slider volumeSlider;
  std::unique_ptr<juce::FileChooser> fileChooser;
  void loadFile();
}

