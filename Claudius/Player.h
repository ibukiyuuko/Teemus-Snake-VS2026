#pragma once		// #pragma once == Compile this file once.

#include "Transform.h"
#include "KeyCode.h"
#include "SDL.h"
#include <vector>

struct RenderManager;

struct Player
{
	Player();//TO DO fix it to not have default constructor

	struct PlayerParts
	{
		SDL_Color color{ 0, 0, 0, 0 };
		SDL_Rect body{ 0, 0, 0, 0 };
	};

	std::vector<PlayerParts> player{};

	//Static == belongs to the class, not the object of the class.
	static const int player_size = 1; //TO DO every time the player eats the apple, make std::vector bigger

	void OnKeyDown(KeyCode key);
	void Render(RenderManager& renderManager);				// A reference or pointer doesn't need to be #include, just a forward declare.
	void Update(double dt);
	void ResetPlayer();

	void ChangePosition(SDL_Rect& rect, int x, int y);

	int size = 10;
	const int movement_speed = 10; //TODO: use static 
	const int starting_x = 300;
	const int starting_y = 300;

	bool moving_right = false; //TODO: enum class or just read input directly
	bool moving_left = false;
	bool moving_up = false;
	bool moving_down = false;
	bool new_snake = false;

	int x_array_difference[player_size] = {};
	int y_array_difference[player_size] = {};

	int player_score = 0;
};