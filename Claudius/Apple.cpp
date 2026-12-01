#pragma once

#include <iostream>
#include "Apple.h"
#include "RenderManager.h"

//Constructor.
Apple::Apple(SDL_Color color, SDL_Rect rect) : color(color), rect(rect)
{

}

void Apple::Render(RenderManager& renderManager)
{
	renderManager.Render(rect, color);
}

int Apple::GetXPos()
{
	return rect.x;
}

int Apple::GetYPos()
{
	return rect.y;
}

void Apple::SetPosition(int x, int y)
{
	rect.x = x;
	rect.y = y;
}


