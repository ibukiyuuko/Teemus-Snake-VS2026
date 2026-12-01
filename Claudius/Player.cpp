#include "Player.h"
#include <cmath>
#include "RenderManager.h"
#include <algorithm>

Player::Player()
{
	SDL_Color color{ 255, 0, 0, 0 };
	SDL_Rect body{ starting_x, starting_y, 10, 10 };

	PlayerParts playerHead{ color, body };
	snakeBody.push_back(playerHead);

	previousBodyPosition.push_back(body);
}

void Player::Grow()
{
	SDL_Color color{ 255, 255, 0, 0 };
	SDL_Rect body = previousBodyPosition.back();

	PlayerParts newPart{ color, body };
	snakeBody.push_back(newPart);
}

void Player::MoveHead()
{
	if (currentKeyboardKey == SDLK_LEFT)
	{
		ChangePosition(snakeBody[0].bodyRect, -movement_speed, 0);

	}
	else if (currentKeyboardKey == SDLK_RIGHT)
	{
		ChangePosition(snakeBody[0].bodyRect, movement_speed, 0);

	}
	else if (currentKeyboardKey == SDLK_UP)
	{
		ChangePosition(snakeBody[0].bodyRect, 0, -movement_speed);
	}
	else if (currentKeyboardKey == SDLK_DOWN)
	{
		ChangePosition(snakeBody[0].bodyRect, 0, movement_speed);
	}
}

void Player::MoveRestBody()
{
	for (int index = 1; index < snakeBody.size(); ++index)
	{
		snakeBody[index].bodyRect.x = previousBodyPosition[index - 1].x;
		snakeBody[index].bodyRect.y = previousBodyPosition[index - 1].y;
	}
}

void Player::Render(RenderManager& renderManager)
{
	for (const auto& playerPart : snakeBody)
	{
		renderManager.Render(playerPart.bodyRect, playerPart.color);
	}
}

void Player::ChangePosition(SDL_Rect& rect, int x, int y)
{
	rect.x += x;
	rect.y += y;
}

int Player::GetBodyXPos(const PlayerParts& bodyPart)
{
	return bodyPart.bodyRect.x;
}

int Player::GetBodyYPos(const PlayerParts& bodyPart)
{
	return  bodyPart.bodyRect.y;
}

void Player::Update(double dt)
{
	previousBodyPosition.clear();

	for (const auto& part : snakeBody)
	{
		previousBodyPosition.push_back(part.bodyRect);
	}

	MoveHead();
	MoveRestBody();
}

void Player::ResetPlayer()
{
	player_score = 0;
	currentKeyboardKey = SDLK_0;

	snakeBody[0].bodyRect.x = starting_x;
	snakeBody[0].bodyRect.y = starting_y;

	previousBodyPosition.clear();

	snakeBody.erase(snakeBody.begin() + 1, snakeBody.end());
}
