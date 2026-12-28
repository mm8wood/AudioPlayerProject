#pragma once
#include "AudioChannel.hpp"

enum State
{
	INITIALIZE,
	TOPLAY,
	LOADING,
	PLAYING,
	STOPPING,
	STOPPED
};

void AudioChannel::Update()
{
	//switch (m_channelState)
	//{
	//case INITIALIZE:
	//	// set channel params here
	//	return;
	//case TOPLAY:
	//	return;
	//case LOADING:
	//	// check for channel to be finished loading
	//	m_channelState = State::TOPLAY;
	//	return;
	//case PLAYING:
	//	return;
	//case STOPPING:
	//	return;
	//case STOPPED:
	//	return;
	//}
}