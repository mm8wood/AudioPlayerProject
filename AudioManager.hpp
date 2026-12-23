#pragma once
#include <fmod.hpp>
#include <fmod_errors.h>

// fmod error check function def and macro
void ERRCHECK_fn(FMOD_RESULT result, const char* file, int line);
#define ERRCHECK(_result) ERRCHECK_fn(_result, __FILE__, __LINE__)

class AudioManager
{
private:
	const int MAX_CHANNELS = 512;

public:
	// singleton for the audiomanager (making it so there is only ever 1 AudioManager)
	AudioManager() = default;
	~AudioManager() = default;
	static AudioManager& Get()
	{
		static AudioManager instance;
		return instance;
	}
	// main FMOD system
	static FMOD::System* fmodSystem;

	// func to initialize the fmodSystem variable
	void InitializeSystem();

	void PlayOneShot(const char* path);

	// updates FMOD system; called once per frame
	void FMODUpdate();

	void FMODRelease();
};