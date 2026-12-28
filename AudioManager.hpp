#pragma once
#include <fmod.hpp>
#include <fmod_errors.h>
#include <random>
#include <span>

// fmod error check function def and macro
void ERRCHECK_fn(FMOD_RESULT result, const char* file, int line);
#define ERRCHECK(_result) ERRCHECK_fn(_result, __FILE__, __LINE__)

class AudioManager
{
private:
	const int MAX_CHANNELS = 512;
	std::mt19937 gen;
	std::random_device rd;

public:
	AudioManager() : gen(rd()) {};
	~AudioManager() = default;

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

	void PlayOneShot(std::span<std::string> soundfile_paths, float randPitchShift);
	FMOD::Channel* PlaySoundNormal(const char* path);
	void StopSound(FMOD::Channel* channel);
	// updates FMOD system; called once per frame
	void FMODUpdate();

	void FMODRelease();
};