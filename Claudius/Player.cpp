#include "Player.h"
#include <cmath>
#include "RenderManager.h"
#include <iostream>

//parts[i].rect = { starting_x + size, starting_y + size, size, size };

Player::Player()
{
	SDL_Color color{ 255, 0, 0, 0 };
	SDL_Rect body{ 0, 0, 10, 10 };

	PlayerParts playerHead{ color, body };
	snakeBody.push_back(playerHead);
}

void Player::Render(RenderManager& renderManager)
{
	for (const auto& playerPart : snakeBody)
	{
		renderManager.Render(playerPart.body, playerPart.color);
	}
}

void Player::ChangePosition(SDL_Rect& rect, int x, int y)
{
	rect.x += x;
	rect.y += y;
}

int Player::GetBodyXPos(const PlayerParts& bodyPart)
{
	return bodyPart.body.x;
}

int Player::GetBodyYPos(const PlayerParts& bodyPart)
{
	return  bodyPart.body.y;
}



void Player::Update(double dt)
{
	if (snakeBody.size() > 2)
	{
		x_array_difference[0] = GetBodyXPos(snakeBody[0]) - GetBodyXPos(snakeBody[1]);
		y_array_difference[0] = GetBodyYPos(snakeBody[0]) - GetBodyYPos(snakeBody[1]);

		for (int i = 1; i < (player_size - 1); i++)//TODO use ranged loop
		{
			x_array_difference[i] = GetBodyXPos(snakeBody[i]) - GetBodyXPos(snakeBody[i + 1]);
			y_array_difference[i] = GetBodyYPos(snakeBody[i]) - GetBodyYPos(snakeBody[i + 1]);
		}
	}
	
	if (currentKeyboardKey == SDLK_LEFT)
	{
		ChangePosition(snakeBody[0].body, -movement_speed, 0);
		//ChangePosition(player[1].body, x_array_difference[0], y_array_difference[0]);

		/*for (int i = 1; i < player_size; i++)
		{
			ChangePosition(player[1].body, x_array_difference[i - 1], y_array_difference[i - 1]);
		}*/
	}
	else if (currentKeyboardKey == SDLK_RIGHT)
	{
		ChangePosition(snakeBody[0].body, movement_speed, 0);
	
	//	parts[0].trans.ChangePosition(x_array_difference[0], y_array_difference[0]);

	//	for (int i = 1; i < player_size; i++)
	//	{
	//		parts[i].trans.ChangePosition(x_array_difference[i - 1], y_array_difference[i - 1]);
	//	}
	}
	else if (currentKeyboardKey == SDLK_UP)
	{
		ChangePosition(snakeBody[0].body, 0, -movement_speed);

	//	parts[0].trans.ChangePosition(x_array_difference[0], y_array_difference[0]);

	//	for (int i = 1; i < player_size; i++)
	//	{
	//		parts[i].trans.ChangePosition(x_array_difference[i - 1], y_array_difference[i - 1]);
	//	}
	}
	else if (currentKeyboardKey == SDLK_DOWN)
	{
		ChangePosition(snakeBody[0].body, 0, movement_speed);

	//	parts[0].trans.ChangePosition(x_array_difference[0], y_array_difference[0]);

	//	for (int i = 1; i < player_size; i++)
	//	{
	//		parts[i].trans.ChangePosition(x_array_difference[i - 1], y_array_difference[i - 1]);
	//	}
	}

	if (currentKeyboardKey == SDLK_LEFT)
	{
		ChangePosition(snakeBody[0].body, -movement_speed, 0);
		//ChangePosition(player[1].body, x_array_difference[0], y_array_difference[0]);

		/*for (int i = 1; i < player_size; i++)
		{
			ChangePosition(player[1].body, x_array_difference[i - 1], y_array_difference[i - 1]);
		}*/
	}
	else if (currentKeyboardKey == SDLK_RIGHT)
	{
		ChangePosition(snakeBody[0].body, movement_speed, 0);

		//	parts[0].trans.ChangePosition(x_array_difference[0], y_array_difference[0]);

		//	for (int i = 1; i < player_size; i++)
		//	{
		//		parts[i].trans.ChangePosition(x_array_difference[i - 1], y_array_difference[i - 1]);
		//	}
	}

}

void Player::ResetPlayer()
{
	player_score = 0;
	currentKeyboardKey = SDLK_0;
	
	snakeBody[0].body.x = starting_x;
	snakeBody[0].body.y = starting_y;
}
