#pragma once
#include "SFML/Graphics.hpp"
#include "SFML/Audio.hpp"
#include "Constants.h"
#include "Math.h"
#include "Player.h"
#include "Apple.h"
#include "Rock.h"
#include <unordered_map>
#include <vector>
#include <map>
#include <sstream>

namespace ApplesGame
{
	struct Game
	{
		Player player;

		// Dynamic array of apples
		Apple* apples = nullptr;
		// Maximum number of allocated apples
		int appleCapacity = 20;
		// Number of apples currently on the field
		int numApples = 20;

		Rock rocks[NUM_ROCKS];

		// Game mode
		int gameMode = MODE_FINITE_APPLES | MODE_ACCELERATION;

		// Global game data
		int numEatenApples = 0;
		bool isGameFinished = false;
		bool isGameWon = false;
		float timeSinceGameFinish = 0.f;
		sf::RectangleShape background;

		// Leaderboard
		std::unordered_map<std::string, int> recordsTable;
		std::vector<sf::Text> recordsTableTexts;

		// Texture
		sf::Texture playerTexture;
		sf::Texture applesTexture;
		sf::Texture rocksTexture;

		// Sound
		sf::SoundBuffer appleEatBuffer;
		sf::SoundBuffer deathBuffer;
		sf::Sound appleEatSound;
		sf::Sound deathSound;

		// Text
		sf::Font font;
		sf::Text uiText;
		sf::Text gameOverText;
		sf::Text leaderboardText;
		sf::FloatRect boundsGameOverText;

	};

	void RestartGame(Game& game);
	void StartNewGame(Game& game, int gameMode);

	void InitGame(Game& game);
	void InitLeaderboard(Game& game);
	void UpdateLeaderboard(Game& game);
	void UpdateGame(Game& game, float deltaTime);
	void FinishGame(Game& game, bool isWon);
	void DrawGame(Game& game, sf::RenderWindow& window);
	void DeinializeGame(Game& game);
}


