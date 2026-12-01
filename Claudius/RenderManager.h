#pragma once

#include <vector>
#include "SDL.h"

struct Transform;
struct Rectangle;
struct Color;

struct RenderManager
{
	struct RectEntry
	{
		const SDL_Rect& rect;
		const SDL_Color& color;
	};

	void Render(const SDL_Rect& rect, const SDL_Color& color);
	void Clear();

	std::vector<RectEntry> rectEntries;
};
