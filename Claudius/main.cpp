
#include "Game.h"
#include <print>
#include <stdexcept>

#undef main

int main()
{
	try
	{
		Game game;
		game.Run();
	}
	catch (const std::exception& e)
	{
		std::print("SDL error: {}", e.what());
	}

	return 0;
}
