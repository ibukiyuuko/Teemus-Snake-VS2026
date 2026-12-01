#pragma once

#include "SDL.h"

struct RenderManager;

struct Apple
{
	Apple(SDL_Color color, SDL_Rect rect);
	void Render(RenderManager& renderManager);

	SDL_Color color{ 0, 0, 0, 0 };
	SDL_Rect rect{ 0, 0, 0, 0 };

	int GetXPos();
	int GetYPos();

	void SetPosition(int x, int y);

	bool new_apple = false;
};