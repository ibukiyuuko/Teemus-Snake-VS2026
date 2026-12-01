#pragma once

#include "SDL.h"

class SDLsystem {
public:	
	explicit SDLsystem(unsigned int flags)
	{
		auto result = SDL_Init(flags);

		if (result == -1) {
			throw std::runtime_error(SDL_GetError());
		}
	}

	~SDLsystem()
	{
		SDL_Quit();
	}

	SDLsystem(const SDLsystem&) = delete;
	SDLsystem operator=(const SDLsystem&) = delete;

	SDLsystem(SDLsystem&&) = delete;
	SDLsystem operator=(SDLsystem&&) = delete;
};