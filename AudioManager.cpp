#pragma once
#include <fmod.hpp>
#include <fmod_errors.h>
#include "AudioManager.hpp"
#include <iostream>
#include <iterator>
#include <random>
#include <windows.h>
#include <string>
#include <span>
#include <array>

// IDK if this is needed
FMOD::System* AudioManager::fmodSystem = nullptr;


// error check definition
void ERRCHECK_fn(FMOD_RESULT result, const char* file, int line)
{
	if (result != FMOD_OK)
	{
		printf("%s(%d): FMOD error %d - %s\n", file, line, result, FMOD_ErrorString(result));
		exit(0);

	}
}

float PitchShift(float inFreq, float numSemitones)
{
	float outFreq = inFreq * std::pow(2, numSemitones / 12);
	return outFreq;
}


// initalizes FMOD system; creates the system and sets max channels and init params
void AudioManager::InitializeSystem()
{
	ERRCHECK(FMOD::System_Create(&fmodSystem));
	ERRCHECK(fmodSystem->init(MAX_CHANNELS, FMOD_INIT_NORMAL, 0));
}

void AudioManager::PlayOneShot(std::span<std::string> soundfile_paths, float randPitchShift = 0)
{
	// TODO: make it so that the same sound can't play twice in a row
	const char* sound_path;
	float randSemitones = 0;
	float freq;

	if (soundfile_paths.size() == 1)
	{
		sound_path = soundfile_paths[0].c_str();
	}
	else
	{
		std::uniform_int_distribution<> dis(0, soundfile_paths.size()-1);
		sound_path = soundfile_paths[dis(gen)].c_str();
	}

	if (randPitchShift != 0)
	{
		std::uniform_real_distribution<> dis(-randPitchShift, randPitchShift);
		randSemitones = dis(gen);
	}

	FMOD::Sound* sound;
	FMOD::Channel* channel;

	ERRCHECK(fmodSystem->createSound(sound_path, FMOD_DEFAULT, nullptr, &sound));
	ERRCHECK(fmodSystem->playSound(sound, nullptr, false, &channel));
	channel->getFrequency(&freq);
	channel->setFrequency(PitchShift(freq, randSemitones));
	//channel->setVolume(0.1f);
}

FMOD::Channel* AudioManager::PlaySoundNormal(const char* path)
{
	FMOD::Sound* sound;
	FMOD::Channel* channel;

	ERRCHECK(fmodSystem->createSound(path, FMOD_DEFAULT, nullptr, &sound));
	ERRCHECK(fmodSystem->playSound(sound, nullptr, false, &channel));
	return channel;
}

void StopSound(FMOD::Channel* channel)
{
	channel->stop();
}

void AudioManager::FMODUpdate()
{
	fmodSystem->update();
}

void AudioManager::FMODRelease()
{
	fmodSystem->release();
}

