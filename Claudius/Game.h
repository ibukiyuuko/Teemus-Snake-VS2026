#pragma once

#include <string>
#include <vector>
#include "Apple.h"
#include "Player.h"
#include "SDLrenderer.hpp"
#include "SDLsystem.hpp"
#include "RenderManager.h"
#include "Window.h"
#include "SDL.h"

class Game
{
	SDLsystem sdl{ SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_TIMER };

	const int WINDOW_WIDTH = 1250;
	const int WINDOW_HEIGHT = 700;
	Window window{ "snake", WINDOW_WIDTH, WINDOW_HEIGHT };

	SDLrenderer renderer { window };

	Player playerOne{ { 255, 0, 0, 0 },{ 300, 300, 10, 10 } };
	Apple apple{ { 0, 255, 0, 0 },{ 100, 200, 10, 10 } };

	int frameRate = 1000 / 20;
	SDL_Color backgroundColor{ 0, 0, 0, 0 };
	bool isRunning = false;

	void SetKeyboardInput(const SDL_Event& event);

public:
	
	Game();
	void Run();

	void Update(double dt);
	void Render(RenderManager& rendererManager, SDLrenderer& renderer);
};