#include "UI.h"
#include <cassert>

namespace ApplesGame
{
	void InitUI(UI& ui)
	{
		assert(ui.font.loadFromFile(
			RESOURCES_PATH + "\\Fonts\\Roboto-Black.ttf"
		));

		// Title
		ui.titleText.setFont(ui.font);
		ui.titleText.setCharacterSize(40);
		ui.titleText.setFillColor(sf::Color::White);
		ui.titleText.setString("APPLES GAME");

		sf::FloatRect titleBounds =
			ui.titleText.getLocalBounds();

		ui.titleText.setOrigin(
			titleBounds.left + titleBounds.width / 2.f,
			titleBounds.top + titleBounds.height / 2.f
		);

		ui.titleText.setPosition(
			SCREEN_WIDTH / 2.f,
			100.f
		);

		// Menu
		ui.menuText.setFont(ui.font);
		ui.menuText.setCharacterSize(20);
		ui.menuText.setFillColor(sf::Color::White);

		ui.menuText.setString(
			"Choose game mode:\n\n"
			"1 - 20 apples + acceleration\n"
			"2 - 20 apples without acceleration\n"
			"3 - 50 apples + acceleration\n"
			"4 - Infinite apples + acceleration\n"
			"5 - Infinite apples without acceleration\n\n"
			"Press 1-5"
		);

		sf::FloatRect menuBounds =
			ui.menuText.getLocalBounds();

		ui.menuText.setOrigin(
			menuBounds.left + menuBounds.width / 2.f,
			menuBounds.top + menuBounds.height / 2.f
		);

		ui.menuText.setPosition(
			SCREEN_WIDTH / 2.f,
			SCREEN_HEIGHT / 2.f
		);
	}


	int ChooseGameMode(UI& ui, sf::RenderWindow& window)
	{
		while (window.isOpen())
		{
			sf::Event event;

			while (window.pollEvent(event))
			{
				if (event.type == sf::Event::Closed)
				{
					window.close();
					break;
				}

				if (event.type == sf::Event::KeyPressed)
				{
					switch (event.key.code)
					{
					case sf::Keyboard::Num1:
						return MODE_FINITE_APPLES |
							MODE_ACCELERATION;

					case sf::Keyboard::Num2:
						return MODE_FINITE_APPLES;

					case sf::Keyboard::Num3:
						return MODE_FINITE_APPLES |
							MODE_50_APPLES |
							MODE_ACCELERATION;

					case sf::Keyboard::Num4:
						return MODE_INFINITE_APPLES |
							MODE_ACCELERATION;

					case sf::Keyboard::Num5:
						return MODE_INFINITE_APPLES;

					default:
						break;
					}
				}
			}

			window.clear(sf::Color::Black);

			window.draw(ui.titleText);
			window.draw(ui.menuText);

			window.display();
		}

		return MODE_FINITE_APPLES | MODE_ACCELERATION;
	}
}