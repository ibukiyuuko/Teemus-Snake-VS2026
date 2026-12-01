// 2019-12-05 Teemu Laiho

#include "Game.h"
#include "SDL.h"
#include <algorithm>

Game::Game()
{
	//TODO fix it
	/*Player playerOne{};
	Apple apple{};*/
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
	playerOne.Update(dt);

	//Player colliding on theirself.
	auto head = playerOne.snakeBody[0].bodyRect;
	auto result = std::find_if(playerOne.snakeBody.begin() + 1, playerOne.snakeBody.end(), [head](auto part) {return part.bodyRect.x == head.x && part.bodyRect.y == head.y;});

	if (result != playerOne.snakeBody.end())
	{
		playerOne.ResetPlayer();
	}

	// Player going out of X or Y bounds.
	if ((playerOne.GetHeadXPos() > WINDOW_WIDTH || playerOne.GetHeadXPos() < 0) || 
		(playerOne.GetHeadYPos() > WINDOW_HEIGHT || playerOne.GetHeadYPos() < 0))
	{
		playerOne.ResetPlayer();
	}

	// Player collide on apple.
	if (playerOne.GetHeadXPos() == apple.GetXPos() && playerOne.GetHeadYPos() == apple.GetYPos())
	{
		playerOne.player_score++;

		playerOne.Grow();

		int newX = (rand() % 125) * 10;
		int newY = (rand() % 70) * 10;
		apple.SetPosition(newX, newY);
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
