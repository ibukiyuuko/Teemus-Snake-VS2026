// 2019-12-05 Teemu Laiho

#include "Game.h"
#include "RenderManager.h"
#include <iostream>
#include "Window.h"
#include "SDLsystem.hpp"
#include "SDL.h"

Game::Game()
{
	Player playerOne{};
	apple.Initialize(10, 10); //TODO: magic numbers
}

void Game::Run()
{
	SDLsystem sdl{ SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_TIMER };

	const int WINDOW_WIDTH = 1250;
	const int WINDOW_HEIGHT = 700;

	Window window{ "snake", WINDOW_WIDTH, WINDOW_HEIGHT };

	auto renderer = SDLrenderer{ window };
	bool running = true;

	RenderManager renderManager;

	float frames = 60.0f;
	float dt = 1.0f / frames;

	SDL_Color black{ 0, 0, 0, 0 };

	while (running)
	{
		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			//switch (event.type)
			//{//TODO: switch clarity
			//case SDL_QUIT: running = false; break;
			//case SDL_KEYDOWN: OnKeyDown(TranslateKeyCode(event.key.keysym.sym)); break;
			//case SDL_KEYUP: OnKeyUp(TranslateKeyCode(event.key.keysym.sym)); break;
			//}
		}

		Update(dt);
		Render(renderManager, renderer);
	}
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
	//for (int i = 0; i < playerOne.player_score; i++) //TODO: use std::find and lambda to reset player
	//{
	//	if (playerOne.GetPosition() == playerOne.parts[i].trans.GetPosition())
	//	{
	//		playerOne.ResetPlayer();
	//	}
	//}

	//// Player going out of X bounds. //TODO: use lambda
	//if (playerOne.trans.GetX() > width || playerOne.trans.GetX() < 0)
	//{
	//	playerOne.ResetPlayer();
	//}

	//// Player going out of Y bounds. //TODO: use lambda
	//if (playerOne.trans.GetY() > height || playerOne.trans.GetY() < 0)
	//{
	//	playerOne.ResetPlayer();
	//}

	//// Player collide on apple.
	//if (playerOne.GetPosition() == apple.GetPosition())
	//{
	//	playerOne.player_score++;
	//	apple.trans.SetPosition((rand() % 125) * 10, (rand() % 70) * 10); //TODO: remove magic numbers
	//}
}

void Game::Render(RenderManager& renderManager, SDLrenderer& renderer) //use const ref if we don't change apples or player color mid-game
{
	SDL_SetRenderDrawColor(renderer.GetPointer(), backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a);
	SDL_RenderClear(renderer.GetPointer());
	for (auto&& entry : renderManager.rectEntries)
	{
		//TO DO: remove rectangle, use SLD_Rect
		SDL_SetRenderDrawColor(renderer.GetPointer(), entry.color.r, entry.color.g, entry.color.b, entry.color.a);
		SDL_RenderFillRect(renderer.GetPointer(), &entry.rect);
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
