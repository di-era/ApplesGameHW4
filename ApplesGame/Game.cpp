#include "Game.h"
#include <cassert>

namespace ApplesGame
{

	void InitLeaderboard(Game& game)
	{
		game.recordsTable.clear();

		game.recordsTable =
		{
			{"John", 0},
			{"Jane", 0},
			{"Alice", 0},
			{"Bob", 0},
			{"Clementine", 0},
			{PLAYER_NAME, 0}
		};

		for (auto& record : game.recordsTable)
		{
			if (record.first != PLAYER_NAME)
			{
				record.second = 10 + rand() % 111;
			}
		}
	}

	void UpdateLeaderboard(Game& game)
	{
		// Update record Player if current result better
		game.recordsTable[PLAYER_NAME] =
			std::max(
				game.recordsTable[PLAYER_NAME],
				game.numEatenApples
			);

		// Clear old text table
		game.recordsTableTexts.clear();

		// Create sort table
		std::multimap<int, std::string> sortedRecordsTable;

		for (const auto& item : game.recordsTable)
		{
			sortedRecordsTable.insert(
				std::make_pair(item.second, item.first)
			);
		}

		// High points to lower points
		auto it = sortedRecordsTable.rbegin();

		for (int i = 0;
			i < MAX_RECORDS_TABLE_SIZE &&
			it != sortedRecordsTable.rend();
			++i, ++it)
		{
			game.recordsTableTexts.emplace_back();

			sf::Text& text = game.recordsTableTexts.back();

			std::stringstream sstream;
			sstream << i + 1 << ". "
				<< it->second
				<< " .......... "
				<< it->first;

			text.setString(sstream.str());
			text.setFont(game.font);
			text.setCharacterSize(22);

			if (it->second == PLAYER_NAME)
			{
				text.setFillColor(sf::Color::Green);
			}
			else
			{
				text.setFillColor(sf::Color::White);
			}

			text.setPosition(
				250.f,
				300.f + i * 35.f
			);
		}
	}

	void RestartGame(Game& game)
	{
		InitPlayer(game.player, game);

		// Init apples
		for (int i = 0; i < game.numApples; ++i)
		{
			InitApple(game.apples[i], game);
		}

		// Init rocks
		for (int i = 0; i < NUM_ROCKS; ++i)
		{
			InitRock(game.rocks[i], game);
		}

		game.numEatenApples = 0;
		game.isGameFinished = false;
		game.isGameWon = false;
		game.timeSinceGameFinish = 0.f;

		game.background.setFillColor(sf::Color::Black);
	}

	void StartNewGame(Game& game, int gameMode)
	{
		game.gameMode = gameMode;

		if (game.gameMode & MODE_50_APPLES)
		{
			game.appleCapacity = APPLES_50;
		}
		else
		{
			game.appleCapacity = APPLES_20;
		}

		delete[] game.apples;
		game.apples = nullptr;
		game.apples = new Apple[game.appleCapacity];
		game.numApples = game.appleCapacity;

		RestartGame(game);
	}

	void InitGame(Game& game)
	{
		assert(game.playerTexture.loadFromFile(RESOURCES_PATH + "\\Player.png"));
		assert(game.applesTexture.loadFromFile(RESOURCES_PATH + "\\Apple.png"));
		assert(game.rocksTexture.loadFromFile(RESOURCES_PATH + "\\Rock.png"));

		assert(game.appleEatBuffer.loadFromFile(RESOURCES_PATH + "\\AppleEat.wav"));
		assert(game.deathBuffer.loadFromFile(RESOURCES_PATH + "\\Death.wav"));

		assert(game.font.loadFromFile("Resources/Fonts/Roboto-Black.ttf"));

		game.appleEatSound.setBuffer(game.appleEatBuffer);
		game.deathSound.setBuffer(game.deathBuffer);

		// Leaderboard
		InitLeaderboard(game);

		game.leaderboardText.setString("===== LEADERBOARD =====");
		game.leaderboardText.setFont(game.font);
		game.leaderboardText.setCharacterSize(24);
		game.leaderboardText.setFillColor(sf::Color::White);
		game.leaderboardText.setPosition(250.f, 220.f);

		// Background
		game.background.setSize(sf::Vector2f(SCREEN_WIDTH, SCREEN_HEIGHT));
		game.background.setFillColor(sf::Color::Black);
		game.background.setPosition(0.f, 0.f);

		// Total score and control help
		game.uiText.setFont(game.font);
		game.uiText.setCharacterSize(16);
		game.uiText.setFillColor(sf::Color::White);
		game.uiText.setPosition(10.f, 10.f);

		// Game over text
		game.gameOverText.setString("GAME OVER");
		game.gameOverText.setFont(game.font);
		game.gameOverText.setCharacterSize(50);
		game.gameOverText.setFillColor(sf::Color::White);
		game.boundsGameOverText = game.gameOverText.getLocalBounds();
		game.gameOverText.setOrigin(game.boundsGameOverText.left + game.boundsGameOverText.width / 2.f,
			game.boundsGameOverText.top + game.boundsGameOverText.height / 2.f);
		game.gameOverText.setPosition(SCREEN_WIDTH / 2.f, 150.f);
	}

	void FinishGame(Game& game, bool isWon)
	{
		game.isGameFinished = true;
		game.isGameWon = isWon;
		game.timeSinceGameFinish = 0.f;

		UpdateLeaderboard(game);
	}

	void UpdateGame(Game& game, float deltaTime)
	{
		// Counter
		game.uiText.setString("Count apples: " + std::to_string(game.numEatenApples) +
			"                                      Press the arrow keys to control your character. Press ESC to exit.");

		// Update game state
		if (!game.isGameFinished)
		{
			// Handle input
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
			{
				game.player.direction = PlayerDirection::Right;
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
			{
				game.player.direction = PlayerDirection::Up;
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
			{
				game.player.direction = PlayerDirection::Left;
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
			{
				game.player.direction = PlayerDirection::Down;
			}

			// Update player state
			const sf::Vector2f spriteScale = (GetSpriteScale(game.player.sprite, { PLAYER_SIZE, PLAYER_SIZE }));

			switch (game.player.direction)
			{
			case PlayerDirection::Right:
			{
				game.player.position.x += game.player.speed * deltaTime;
				game.player.sprite.setScale(spriteScale.x, spriteScale.y);
				game.player.sprite.setRotation(0.f);
				break;
			}
			case PlayerDirection::Up:
			{
				game.player.position.y -= game.player.speed * deltaTime;
				game.player.sprite.setScale(spriteScale.y, spriteScale.y);
				game.player.sprite.setRotation(-90.f);
				break;
			}
			case PlayerDirection::Left:
			{
				game.player.position.x -= game.player.speed * deltaTime;
				game.player.sprite.setScale(-spriteScale.x, spriteScale.y);
				game.player.sprite.setRotation(0.f);
				break;
			}
			case PlayerDirection::Down:
			{
				game.player.position.y += game.player.speed * deltaTime;
				game.player.sprite.setScale(spriteScale.x, spriteScale.y);
				game.player.sprite.setRotation(90.f);
				break;
			}
			}

			// Find player collisions with apples
			for (int i = 0; i < game.numApples; ++i)
			{
				if (IsCirclesCollide(
					game.player.position,
					PLAYER_SIZE / 2.f,
					game.apples[i].position,
					APPLE_SIZE / 2.f))
				{
					game.appleEatSound.play();
					++game.numEatenApples;

					if (game.gameMode & MODE_ACCELERATION)
					{
						game.player.speed += ACCELERATION;
					}

					if (game.gameMode & MODE_INFINITE_APPLES)
					{
						// In infinite mode the apple moves to a new position
						game.apples[i].position =
							GetRandomPositionInScreen(
								SCREEN_WIDTH,
								SCREEN_HEIGHT
							);
					}
					else
					{
						// In finite mode the apple must disappear
						game.apples[i] = game.apples[game.numApples - 1];
						--game.numApples;

						// All apples were eaten
						if (game.numApples == 0)
						{
							FinishGame(game, true);
						}
						break;
					}
				}
			}

			// Find player collisions with rocks
			for (int i = 0; i < NUM_ROCKS; ++i)
			{
				if (IsRectanglesCollide(game.player.position, { PLAYER_SIZE, PLAYER_SIZE },
					game.rocks[i].position, { ROCK_SIZE, ROCK_SIZE }))
				{
					game.deathSound.play();
					FinishGame(game, false);
					break;
				}
			}

			// Check screen borders collision
			if (game.player.position.x - PLAYER_SIZE / 2.f < 0.f || game.player.position.x + PLAYER_SIZE / 2.f > SCREEN_WIDTH ||
				game.player.position.y - PLAYER_SIZE / 2.f < 0.f || game.player.position.y + PLAYER_SIZE / 2.f > SCREEN_HEIGHT)
			{
				game.deathSound.play();
				FinishGame(game, false);
			}
		}
		else
		{
			if (game.timeSinceGameFinish <= PAUSE_LENGTH)
			{
				game.timeSinceGameFinish += deltaTime;
				game.background.setFillColor(sf::Color::Red);
			}
		}
	}

	void DrawGame(Game& game, sf::RenderWindow& window)
	{
		window.draw(game.background);
		DrawPlayer(game.player, window);

		for (int i = 0; i < game.numApples; ++i)
		{
			DrawApples(game.apples[i], window);
		}
		
		for (int i = 0; i < NUM_ROCKS; ++i)
		{
			DrawRocks(game.rocks[i], window);
		}
		window.draw(game.uiText);

		if (game.isGameFinished)
		{
			if (game.isGameWon)
			{
				game.gameOverText.setString("  YOU WIN");
			}
			else
			{
				game.gameOverText.setString("GAME OVER");
			}

			window.draw(game.gameOverText);

			// Leaderboard title
			window.draw(game.leaderboardText);

			// Leaderboard rows
			for (const sf::Text& text : game.recordsTableTexts)
			{
				window.draw(text);
			}
		}
	}

	void DeinializeGame(Game& game)
	{
		delete[] game.apples;
		game.apples = nullptr;
	}
}
