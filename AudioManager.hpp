#pragma once
#include <fmod.hpp>
#include <fmod_errors.h>

class AudioManager
{
private:
	AudioManager() = default;
	~AudioManager() = default;
	const int MAX_CHANNELS = 512;

public:
	// singleton for the audiomanager (making it so there is only ever 1 AudioManager)
	static AudioManager& Get()
	{
		static AudioManager instance;
		return instance;
	}
	// main FMOD system
	static FMOD::System* fmodSystem;

	// func to initialize the fmodSystem variable
	void InitializeSystem();

	void PlaySound();

	// updates FMOD system; called once per frame
	void FMODUpdate();

	void FMODRelease();
};