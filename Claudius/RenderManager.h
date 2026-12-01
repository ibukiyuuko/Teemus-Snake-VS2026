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
		const Rectangle& rect;
		const SDL_Color& color;
		const Transform& trans;
	};

	void Render(const Rectangle& rect, const SDL_Color& color, const Transform& trans);
	void Clear();

	std::vector<RectEntry> rectEntries;
};
