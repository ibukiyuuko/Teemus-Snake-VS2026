#pragma once

#include "KeyCode.h"
#include "SDL.h"

struct RenderManager;

struct Apple
{
	Apple();
	void Render(RenderManager& renderManager);

	SDL_Rect rect{100, 200, 10, 10};
	const SDL_Color color { 0, 255, 0, 0 };

	int GetXPos();
	int GetYPos();

	void SetPosition(int x, int y);

	bool new_apple = false;
};