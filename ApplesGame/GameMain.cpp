// ©2023, XYZ School. All rights reserved.
// Authored by Aleksandr Rybalka (polterageist@gmail.com)

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <ctime>
#include "Constants.h"
#include "Game.h"
#include "UI.h"

int main()
{
	using namespace ApplesGame;

	int seed = (int)time(nullptr);
	srand(seed);

	sf::RenderWindow window(
		sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT),
		"Apples game!"
	);

	// Initialize UI
	UI ui;
	InitUI(ui);

	// Initialize game resources only once
	Game game;
	InitGame(game);

	// Game loop
	while (window.isOpen())
	{
		// Choose game mode
		int gameMode = ChooseGameMode(ui, window);

		if (!window.isOpen())
		{
			break;
		}

		// Start new game with selected mode
		StartNewGame(game, gameMode);

		// Init game clock
		sf::Clock gameClock;
		float lastTime = gameClock.getElapsedTime().asSeconds();

		// Play selected game
		while (window.isOpen())
		{
			sf::sleep(sf::milliseconds(16));

			float currentTime =
				gameClock.getElapsedTime().asSeconds();

			float deltaTime = currentTime - lastTime;
			lastTime = currentTime;

			// Read events
			sf::Event event;

			while (window.pollEvent(event))
			{
				if (event.type == sf::Event::Closed)
				{
					window.close();
					break;
				}

				if (event.type == sf::Event::KeyPressed &&
					event.key.code == sf::Keyboard::Escape)
				{
					window.close();
					break;
				}
			}

			if (!window.isOpen())
			{
				break;
			}

			// Update game
			UpdateGame(game, deltaTime);

			// Draw game
			window.clear();
			DrawGame(game, window);
			window.display();

			// Game Over finished
			if (game.isGameFinished &&
				game.timeSinceGameFinish > PAUSE_LENGTH)
			{
				break;
			}
		}
	}

	// Free dynamically allocated memory
	DeinializeGame(game);

	return 0;
}
