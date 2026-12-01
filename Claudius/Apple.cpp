#pragma once

#include <iostream>
#include "Apple.h"
#include "RenderManager.h"

//Constructor.
Apple::Apple()
{

}

void Apple::Initialize(unsigned int width, unsigned int height)
{
	rect.SetBounds(0, 0, width, height);
	trans.SetPosition(100, 200);
}

void Apple::Render(RenderManager& renderManager)
{
	renderManager.Render(rect, color, trans);
}


