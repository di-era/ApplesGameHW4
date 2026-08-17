#include "Game.h"
#include <cassert>

namespace ApplesGame
{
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
		game.timeSinceGameFinish = 0.f;

		game.background.setFillColor(sf::Color::Black);
	}

	void StartNewGame(Game& game, float gameMode)
	{
		game.gameMode = gameMode;

		// Determine number of apples
		if (game.gameMode & MODE_50_APPLES)
		{
			game.numApples = APPLES_50;
		}
		else
		{
			game.numApples = APPLES_20;
		}

		// Remove old apple array
		delete[] game.apples;
		game.apples = nullptr;

		// Allocate new apple array
		game.apples = new Apple[game.numApples];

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
		game.gameOverText.setPosition(SCREEN_WIDTH / 2.f, SCREEN_HEIGHT / 2.f);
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
				if (IsCirclesCollide(game.player.position, PLAYER_SIZE / 2.f,
					game.apples[i].position, APPLE_SIZE / 2.f))
				{
					game.appleEatSound.play();
					game.apples[i].position = GetRandomPositionInScreen(SCREEN_WIDTH, SCREEN_HEIGHT);
					++game.numEatenApples;

					// Accelerate player only if the mode is enabled
					if (game.gameMode & MODE_ACCELERATION)
					{
						game.player.speed += ACCELERATION;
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
					game.isGameFinished = true;
					game.timeSinceGameFinish = 0.f;
				}
			}

			// Check screen borders collision
			if (game.player.position.x - PLAYER_SIZE / 2.f < 0.f || game.player.position.x + PLAYER_SIZE / 2.f > SCREEN_WIDTH ||
				game.player.position.y - PLAYER_SIZE / 2.f < 0.f || game.player.position.y + PLAYER_SIZE / 2.f > SCREEN_HEIGHT)
			{
				game.deathSound.play();
				game.isGameFinished = true;
				game.timeSinceGameFinish = 0.f;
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
			window.draw(game.gameOverText);
		}
	}

	void DeinializeGame(Game& game)
	{
		delete[] game.apples;
		game.apples = nullptr;
	}
}
