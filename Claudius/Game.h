#pragma once

#include <string>
#include <vector>
#include "KeyCode.h"
#include "Apple.h"
#include "Player.h"
#include "SDLrenderer.hpp"
#include "SDLsystem.hpp"
#include "RenderManager.h"
#include "Window.h"

class Game
{
	SDLsystem sdl{ SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_TIMER };

	const int WINDOW_WIDTH = 1250;
	const int WINDOW_HEIGHT = 700;
	Window window{ "snake", WINDOW_WIDTH, WINDOW_HEIGHT };

	SDLrenderer renderer { window };

	Player playerOne; //TODO: initialize values
	Apple apple; //TODO: initialize values

	int frameRate = 1000 / 20;
	SDL_Color backgroundColor{ 0, 0, 0, 0 };

public:
	//Teemu Code Begin.

	//TO DO put renderer, window here

	// float timer; <- can be used in delta time
	// float updateInterval; <- check Game.h

	Game();
	void Run();

	void Update(double dt);
	void Render(RenderManager& rendererManager, SDLrenderer& renderer);
	void OnKeyDown(KeyCode key);
	void OnKeyUp(KeyCode key);
};