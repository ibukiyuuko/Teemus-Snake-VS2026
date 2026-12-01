// 2019-12-05 Teemu Laiho

#include "Game.h"
#include "SDL.h"

Game::Game()
{
	Player playerOne{};
	apple.Initialize(10, 10); //TODO: magic numbers
}

void Game::SetKeyboardInput(const SDL_Event& event)
{
	if (event.type == SDL_KEYDOWN)
	{
		if (event.key.keysym.sym == SDLK_LEFT)
		{
			playerOne.currentKeyboardKey = SDLK_LEFT;
		}
		else if (event.key.keysym.sym == SDLK_RIGHT)
		{
			playerOne.currentKeyboardKey = SDLK_RIGHT;
		}
		else if (event.key.keysym.sym == SDLK_UP)
		{
			playerOne.currentKeyboardKey = SDLK_UP;
		}
		else if (event.key.keysym.sym == SDLK_DOWN)
		{
			playerOne.currentKeyboardKey = SDLK_DOWN;
		}
	}
	else if (event.type == SDL_QUIT)
	{
		isRunning = false;
	}
}


void Game::Run()
{
	isRunning = true;

	RenderManager renderManager;

	float frames = 60.0f;
	float dt = 1.0f / frames;

	while (isRunning)
	{
		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			SetKeyboardInput(event);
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

	// Player going out of X bounds. //TODO: use lambda
	if (playerOne.GetBodyXPos(playerOne.snakeBody[0]) > WINDOW_WIDTH || playerOne.GetBodyXPos(playerOne.snakeBody[0]) < 0)
	{
		playerOne.ResetPlayer();
	}

	// Player going out of Y bounds. //TODO: use lambda
	if (playerOne.GetBodyYPos(playerOne.snakeBody[0]) > WINDOW_HEIGHT || playerOne.GetBodyYPos(playerOne.snakeBody[0]) < 0)
	{
		playerOne.ResetPlayer();
	}

	// Player collide on apple.
	if (playerOne.GetBodyXPos(playerOne.snakeBody[0]) == apple.GetPosition().x && playerOne.GetBodyYPos(playerOne.snakeBody[0]) == apple.GetPosition().y)
	{
		playerOne.player_score++;
		apple.trans.SetPosition((rand() % 125) * 10, (rand() % 70) * 10); //TODO: remove magic numbers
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
		SDL_RenderFillRect(renderer.GetPointer(), &entry.rect);
	}
	SDL_RenderPresent(renderer.GetPointer());
	renderManager.Clear();
	SDL_Delay(frameRate);


	playerOne.Render(renderManager);
	apple.Render(renderManager);
}
