#pragma once
#include <fmod.hpp>
#include <fmod_errors.h>
#include "AudioManager.hpp"

// IDK if this is needed
FMOD::System* AudioManager::fmodSystem = nullptr;

// initalizes FMOD system; creates the system and sets max channels and init params
void AudioManager::InitializeSystem()
{
	auto result = FMOD::System_Create(&fmodSystem);
	// TODO: errcheck
	result = fmodSystem->init(MAX_CHANNELS, FMOD_INIT_NORMAL, 0);

}

void AudioManager::PlaySound()
{

}

void AudioManager::FMODUpdate()
{
	fmodSystem->update();
}

void AudioManager::FMODRelease()
{
	fmodSystem->release();
}