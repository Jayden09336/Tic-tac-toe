#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "Board.h"

class Game
{
	bool m_running = true;
	sf::RenderWindow m_window;
	sf::Texture texture;
	sf::Sprite sprite; // Must be declared AFTER 'texture' so 'texture' initializes first
	std::vector<sf::Text> texts;
	std::vector<sf::Shape*> shapes;
	sf::Font font;

	bool xPlayerTurn = true;

	Board main_board;

public:
	// Initialize 'sprite(texture)' here because sf::Sprite has no default constructor in SFML 3
	inline Game() : sprite(texture) { init(); }

	inline void init()
	{
		// sf::VideoMode now takes an sf::Vector2u ({width, height}) instead of two separate ints
		m_window.create(sf::VideoMode({ 1000, 1000 }), "Tic Tac Toe: Winner-Takes-Chicken-Dinner");
		m_window.setFramerateLimit(60);

		DrawBoard();
	}

	void DrawX(sf::Color color, float posX, float posY);
	void DrawO(sf::Color color, float posX, float posY);
	void DrawBoard();

	void DrawText(sf::Color color, float sizeX, float sizeY, float posX, float posY, std::string text);
	void DrawRetry();

	void DrawRectangle(float sizeX, float sizeY, float posX, float posY);

	void sUserInput();
	void switchPlayer();

	bool rectTopointCollsion(const float& pointX, const float& pointY,
							 const float& rectWidth, const float& rectHeight,const float& rectX, const float& rectY);

	void sRender();

	inline void run()
	{
		while (m_running)
		{
			sRender();
			sUserInput();
		}
	}
};
