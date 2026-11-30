#pragma once

#include <string>
#include <vector>
#include "KeyCode.h"
#include "Apple.h"
#include "Player.h"

struct RenderManager;
struct ResourceManager;

class Game
{
	Player playerOne; //TODO: initialize values
	Apple apple; //TODO: initialize values

	ResourceManager& m_resourceManager;

public:
	//Teemu Code Begin.

	// float timer; <- can be used in delta time
	// float updateInterval; <- check Game.h

	int width = 500;
	int height = 500; 

	Game(ResourceManager& resourceManager, int width, int height);
	~Game();
	void Update(double dt);
	void Render(RenderManager& rendererManager);
	void OnKeyDown(KeyCode key);
	void OnKeyUp(KeyCode key);
};