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
	player.push_back(playerHead);
}

void Player::Render(RenderManager& renderManager)
{
	for (const auto& playerPart : player)
	{
		renderManager.Render(playerPart.body, playerPart.color);
	}
}

void Player::ChangePosition(SDL_Rect& rect, int x, int y)
{
	rect.x += x;
	rect.y += y;
}

void Player::Update(double dt)
{
	//x_array_difference[0] = snakeHead.x - parts[0].rect.x;
	//y_array_difference[0] = snakeHead.y - parts[0].rect.y;

	//for (int i = 1; i < (player_size - 1); i++)//TODO use ranged loop
	//{
	//	x_array_difference[i] = parts[i].rect.x - parts[i + 1].rect.x; //TO DO make function
	//	y_array_difference[i] = parts[i].rect.y - parts[i + 1].rect.y;
	//}

	//if (moving_left == true)
	//{
	//	ChangePosition(snakeHead, -movement_speed, 0);
	//	ChangePosition(parts[0], x_array_difference[0], y_array_difference[0]);
	//	parts[0].trans.ChangePosition(x_array_difference[0], y_array_difference[0]);

	//	for (int i = 1; i < player_size; i++)
	//	{
	//		parts[i].trans.ChangePosition(x_array_difference[i - 1], y_array_difference[i - 1]);
	//	}
	//}
	//else if (moving_right == true)
	//{
	//	trans.ChangePosition(movement_speed, 0);
	//	parts[0].trans.ChangePosition(x_array_difference[0], y_array_difference[0]);

	//	for (int i = 1; i < player_size; i++)
	//	{
	//		parts[i].trans.ChangePosition(x_array_difference[i - 1], y_array_difference[i - 1]);
	//	}
	//}
	//else if (moving_up == true)
	//{
	//	trans.ChangePosition(0, -movement_speed);
	//	parts[0].trans.ChangePosition(x_array_difference[0], y_array_difference[0]);

	//	for (int i = 1; i < player_size; i++)
	//	{
	//		parts[i].trans.ChangePosition(x_array_difference[i - 1], y_array_difference[i - 1]);
	//	}
	//}
	//else if (moving_down == true)
	//{
	//	trans.ChangePosition(0, movement_speed);
	//	parts[0].trans.ChangePosition(x_array_difference[0], y_array_difference[0]);

	//	for (int i = 1; i < player_size; i++)
	//	{
	//		parts[i].trans.ChangePosition(x_array_difference[i - 1], y_array_difference[i - 1]);
	//	}
	//}
}

void Player::OnKeyDown(KeyCode key)
{
	if (key == KeyCode::LEFT_ARROW)
	{
		moving_left = true; //TODO: use struct and change only needed boolean
		moving_right = false;
		moving_up = false;
		moving_down = false;
	}
	else if (key == KeyCode::RIGHT_ARROW)
	{
		moving_left = false;
		moving_right = true;
		moving_up = false;
		moving_down = false;
	}
	else if (key == KeyCode::UP_ARROW)
	{
		moving_left = false;
		moving_right = false;
		moving_up = true;
		moving_down = false;
	}
	else if (key == KeyCode::DOWN_ARROW)
	{
		moving_left = false;
		moving_right = false;
		moving_up = false;
		moving_down = true;
	}
}

void Player::ResetPlayer()
{
	player_score = 0;
	moving_right = false;
	moving_left = false;
	moving_up = false;
	moving_down = false;

	//trans.SetPosition(starting_x, starting_y);
}
