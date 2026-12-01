#pragma once

#include <vector>
#include <SDL_pixels.h>
#include <SDL_rect.h>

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
