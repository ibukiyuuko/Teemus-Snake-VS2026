#include "RenderManager.h"
#include "SDL.h"

void RenderManager::Render(const SDL_Rect& rect, const SDL_Color& color)
{
	rectEntries.push_back({ rect, color});
}

void RenderManager::Clear()
{
	rectEntries.clear();
}