#pragma once
#include <fmod.hpp>
#include <fmod_errors.h>
#include "AudioManager.hpp"
#include <iostream>

// IDK if this is needed
FMOD::System* AudioManager::fmodSystem = nullptr;

// error check definition
void ERRCHECK_fn(FMOD_RESULT result, const char* file, int line)
{
	if (result != FMOD_OK)
	{
		printf("%s(%d): FMOD error %d - %s\n", file, line, result, FMOD_ErrorString(result));
		exit(-1);
	}
}

// initalizes FMOD system; creates the system and sets max channels and init params
void AudioManager::InitializeSystem()
{
	ERRCHECK(FMOD::System_Create(&fmodSystem));
	ERRCHECK(fmodSystem->init(MAX_CHANNELS, FMOD_INIT_NORMAL, 0));

}

void AudioManager::PlayOneShot(const char* path)
{
	FMOD::Sound* sound;
	FMOD::Channel* channel;

	ERRCHECK(fmodSystem->createSound(path, FMOD_DEFAULT, nullptr, &sound));
	ERRCHECK(fmodSystem->playSound(sound, nullptr, false, &channel));
	//channel->setVolume(0.1f);
}

void AudioManager::FMODUpdate()
{
	fmodSystem->update();
}

void AudioManager::FMODRelease()
{
	fmodSystem->release();
}