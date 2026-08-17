#pragma once

#include <SFML/Graphics.hpp>
#include "Constants.h"

namespace ApplesGame
{
	struct UI
	{
		sf::Font font;

		sf::Text titleText;
		sf::Text menuText;

	};

	void InitUI(UI& ui);

	int ChooseGameMode(UI& ui, sf::RenderWindow& window);
}