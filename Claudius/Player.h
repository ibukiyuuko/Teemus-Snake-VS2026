#pragma once		// #pragma once == Compile this file once.

#include <SDL_pixels.h>
#include <SDL_rect.h>
#include <vector>
#include <SDL_keycode.h>

struct RenderManager;

struct Player
{
	Player(SDL_Color color, SDL_Rect rect);

	struct SnakePart
	{
		SDL_Color color{ 0, 0, 0, 0 };
		SDL_Rect bodyRect{ 0, 0, 0, 0 };
	};

	std::vector<SnakePart> snake{};

	void Grow();
	void MoveHead();
	void MoveRestBody();
	void Render(RenderManager& renderManager);
	void Update(double dt);
	void ResetPlayer();

	void ChangePosition(SDL_Rect& rect, int x, int y);
	int GetHeadXPos();
	int GetHeadYPos();

	static const int movement_speed = 10;
	const int starting_x = 300;
	const int starting_y = 300;

	int player_score = 0;

	std::vector<SDL_Rect> previousBodyPosition = {};
	SDL_Keycode currentKeyboardKey = SDLK_0; //key invalid value
};