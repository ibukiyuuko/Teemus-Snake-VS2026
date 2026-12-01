// 2019-12-05 Teemu Laiho

#include "Game.h"
#include "RenderManager.h"
#include <iostream>

Game::Game(int width, int height) :  width(width), height(height)
{
	//Player test, moving two players to collide with each other.
	playerOne.Initialize();
	apple.Initialize(10, 10); //TODO: magic numbers
}


void Game::Update(double dt)
{
	// dt means delta time.
	// timer += dt; <- check Game.h
	// if (timer > updateInterval)
	//{
	// update snake movement
	// timer = 0.0f; or timer -= updateInterval;
	//}

	playerOne.Update(dt);

	// Player colliding on theirself.
	for (int i = 0; i < playerOne.player_score; i++) //TODO: use std::find and lambda to reset player
	{
		if (playerOne.trans.GetPosition() == playerOne.parts[i].trans.GetPosition())
		{
			playerOne.ResetPlayer();
		}
	}

	// Player going out of X bounds. //TODO: use lambda
	if (playerOne.trans.GetX() > width || playerOne.trans.GetX() < 0)
	{
		playerOne.ResetPlayer();
	}

	// Player going out of Y bounds. //TODO: use lambda
	if (playerOne.trans.GetY() > height || playerOne.trans.GetY() < 0)
	{
		playerOne.ResetPlayer();
	}

	// Player collide on apple.
	if (playerOne.trans.GetPosition() == apple.trans.GetPosition())
	{
		playerOne.player_score++;
		apple.trans.SetPosition((rand() % 125) * 10.0f, (rand() % 70) * 10.0f); //TODO: remove magic numbers
	}
}

void Game::Render(RenderManager& renderManager, SDLrenderer& renderer) //use const ref if we don't change apples or player color mid-game
{
	SDL_SetRenderDrawColor(renderer.GetPointer(), backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a);
	SDL_RenderClear(renderer.GetPointer());
	for (auto&& entry : renderManager.rectEntries)
	{
		//TO DO: remove rectangle, use SLD_Rect
		SDL_SetRenderDrawColor(renderer.GetPointer(), entry.color.r, entry.color.g, entry.color.b, entry.color.a);
		SDL_Rect rect{ static_cast<int>(entry.trans.position.x),
					   static_cast<int>(entry.trans.position.y),
					   entry.rect.w,
					   entry.rect.h };
		SDL_RenderFillRect(renderer.GetPointer(), &rect);
	}
	SDL_RenderPresent(renderer.GetPointer());
	renderManager.Clear();
	SDL_Delay(frameRate);


	playerOne.Render(renderManager);
	apple.Render(renderManager);
}

void Game::OnKeyDown(KeyCode key)
{
	playerOne.OnKeyDown(key);
}

void Game::OnKeyUp(KeyCode key)
{
}
