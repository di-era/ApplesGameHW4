#pragma once
#include <string>

namespace ApplesGame
{
	const std::string RESOURCES_PATH = "Resources/";
	const int SCREEN_WIDTH = 800;
	const int SCREEN_HEIGHT = 600;

	const float INITIAL_SPEED = 100.f; // Pixels per second
	const float PLAYER_SIZE = 20.f;
	const float ACCELERATION = 20.f; // Pixels per second

	const int APPLES_20 = 20; // new
	const int APPLES_50 = 50; // new

	const float APPLE_SIZE = 20.f;
	const float PAUSE_LENGTH = 3.f;

	const int NUM_ROCKS = 10;
	const float ROCK_SIZE = 15.f;

	// Game mode bit masks
	const int MODE_FINITE_APPLES = 1 << 0; // new
	const int MODE_INFINITE_APPLES = 1 << 1; // new
	const int MODE_50_APPLES = 1 << 2; // new
	const int MODE_ACCELERATION = 1 << 3; // new
}

