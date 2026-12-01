#pragma once

#include <string>
#include <vector>
#include "KeyCode.h"
#include "Apple.h"
#include "Player.h"
#include "SDLrenderer.hpp"
#include "Window.h"

class Game
{
	Player playerOne; //TODO: initialize values
	Apple apple; //TODO: initialize values

	int frameRate = 1000 / 20;
	SDL_Color backgroundColor{ 0, 0, 0, 0 };

public:
	//Teemu Code Begin.

	// float timer; <- can be used in delta time
	// float updateInterval; <- check Game.h

	Game();
	void Run();

	void Update(double dt);
	void Render(RenderManager& rendererManager, SDLrenderer& renderer);
	void OnKeyDown(KeyCode key);
	void OnKeyUp(KeyCode key);
};