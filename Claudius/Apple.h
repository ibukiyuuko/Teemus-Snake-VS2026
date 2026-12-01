#pragma once

#include "KeyCode.h"
#include "Rectangle.h"
#include "Transform.h"
#include "SDL.h"

struct RenderManager; //<- Kinda like #include "RenderManager.h", not exactly. Can't use functions. Google forward declaration.

struct Apple
{
	Apple();
	void Render(RenderManager& renderManager);
	void Initialize(unsigned int width, unsigned int height);

	SDL_Rect rect; //TODO: initialize values
	const SDL_Color color { 0, 255, 0, 0 };
	Transform trans; //TODO: initialize values

	bool new_apple = false; //TO DO use setter and getter and make this value private?

	Vector2 GetPosition();
};