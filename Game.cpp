#include <iostream>
#include "Game.h"

void Game::DrawX(sf::Color color, float posX, float posY)
{
	sf::Text text(font, "X", 200);
	text.setFillColor(color);

	sf::FloatRect bounds = text.getLocalBounds();
	text.setOrigin({ bounds.position.x + (bounds.size.x / 2.f), bounds.position.y + (bounds.size.y / 2.f) });

	std::cout << bounds.position.x << '\n' << bounds.size.x << std::endl;

	text.setPosition({ posX, posY });

	texts.push_back(text);
}

void Game::DrawO(sf::Color color, float posX, float posY)
{
	sf::Text text(font, "O", 200);
	text.setFillColor(color);

	sf::FloatRect bounds = text.getLocalBounds();
	text.setOrigin({ bounds.position.x + (bounds.size.x / 2.f), bounds.position.y + (bounds.size.y / 2.f) });

	std::cout << bounds.position.x << '\n' << bounds.size.x << std::endl;

	text.setPosition({ posX, posY });

	texts.push_back(text);
}

void Game::DrawBoard()
{
	if (!texture.loadFromFile("C:\\Users\\Jayden09336\\Documents\\C++\\FriendlyGroupedProject\\Placeholder1\\Tic-Tac-Toe_Board.png"))
	{
		std::cerr << "Error loading texture" << std::endl;
	}

	// Note: In SFML 3, sf::Sprite no longer has a default constructor.
	// If 'sprite' is a member variable in Game.h, initialize it with 'texture' there, 
	// or pass 'true' here to resize the texture rect when reassigning:
	sprite.setTexture(texture, true);

	sprite.setOrigin({ texture.getSize().x / 2.0f, texture.getSize().y / 2.0f });
	sprite.setPosition({ m_window.getSize().x / 2.0f, m_window.getSize().y / 2.0f });

	if (!font.openFromFile("arial.ttf"))
	{
		std::cerr << "Error loading font" << std::endl;
	}
}

void Game::DrawText(sf::Color color, float sizeX, float sizeY, float posX, float posY, std::string text)
{
	sf::Text sfText(font, text, 100);
	sfText.setFillColor(color);

	sf::FloatRect bounds = sfText.getLocalBounds();
	sfText.setOrigin({ bounds.position.x + (bounds.size.x / 2.f), bounds.position.y + (bounds.size.y / 2.f) });

	sfText.setPosition({ posX, posY });

	m_window.draw(sfText);
}

void Game::DrawRetry()
{
	DrawText(sf::Color::Black, 100, 100, m_window.getSize().x / 2.0f, m_window.getSize().y / 2.0f + 100, "Retry");
	DrawRectangle(300, 150, m_window.getSize().x / 2.0f, m_window.getSize().y / 2.0f + 100);
}

void Game::DrawRectangle(float sizeX, float sizeY, float posX, float posY)
{
	sf::Shape* shape = new sf::RectangleShape({ sizeX, sizeY });
	shape->setPosition({ posX, posY });
	shape->setFillColor(sf::Color::Transparent);

	sf::FloatRect bounds = shape->getLocalBounds();
	shape->setOrigin({ bounds.position.x + (bounds.size.x / 2.f), bounds.position.y + (bounds.size.y / 2.f) });


	shape->setOutlineColor(sf::Color::Black);
	shape->setOutlineThickness(2);
	m_window.draw(*shape);
}

void Game::sUserInput()
{
	while (const std::optional event = m_window.pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			m_running = false;
		}

		if (const auto* mouseButtonPressed = event->getIf<sf::Event::MouseButtonPressed>())
		{
			if (mouseButtonPressed->button == sf::Mouse::Button::Left)
			{
				float mouseX = static_cast<float>(mouseButtonPressed->position.x);
				float mouseY = static_cast<float>(mouseButtonPressed->position.y);

				if(main_board.check_board_state() != CONTINUE)
				{
					if(rectTopointCollsion(mouseX, mouseY, 350, 520, 300, 160))
					{
						main_board.clearBoard();
						texts.clear();
						DrawBoard();
					}
				}
				else if (rectTopointCollsion(mouseX, mouseY, 202, 239, 195, 170))
				{
					if (main_board.value_at(0, 0) == empty)
					{
						main_board.set_board_value(0, 0, xPlayerTurn);
						if (main_board.value_at(0, 0) == X)
						{
							DrawX(sf::Color::Black, 305, 327);
						}
						else
						{
							DrawO(sf::Color::Black, 305, 327);
						}
						switchPlayer();
					}
				}
				else if (rectTopointCollsion(mouseX, mouseY, 405, 239, 195, 170))
				{
					if (main_board.value_at(1, 0) == empty)
					{
						main_board.set_board_value(1, 0, xPlayerTurn);
						if (main_board.value_at(1, 0) == X)
						{
							DrawX(sf::Color::Black, 508, 327);
						}
						else
						{
							DrawO(sf::Color::Black, 508, 327);
						}
						switchPlayer();
					}
				}
				else if (rectTopointCollsion(mouseX, mouseY, 602, 239, 195, 170))
				{
					if (main_board.value_at(2, 0) == empty)
					{
						main_board.set_board_value(2, 0, xPlayerTurn);
						if (main_board.value_at(2, 0) == X)
						{
							DrawX(sf::Color::Black, 705, 327);
						}
						else
						{
							DrawO(sf::Color::Black, 705, 327);
						}
						switchPlayer();
					}
				}
				else if (rectTopointCollsion(mouseX, mouseY, 202, 415, 195, 170))
				{
					if (main_board.value_at(0, 1) == empty)
					{
						main_board.set_board_value(0, 1, xPlayerTurn);
						if (main_board.value_at(0, 1) == X)
						{
							DrawX(sf::Color::Black, 305, 503);
						}
						else
						{
							DrawO(sf::Color::Black, 305, 503);
						}
						switchPlayer();
					}
				}
				else if (rectTopointCollsion(mouseX, mouseY, 405, 415, 195, 170))
				{
					if (main_board.value_at(1, 1) == empty)
					{
						main_board.set_board_value(1, 1, xPlayerTurn);
						if (main_board.value_at(1, 1) == X)
						{
							DrawX(sf::Color::Black, 508, 503);
						}
						else
						{
							DrawO(sf::Color::Black, 508, 503);
						}
						switchPlayer();
					}
				}
				else if (rectTopointCollsion(mouseX, mouseY, 602, 415, 195, 170))
				{
					if (main_board.value_at(2, 1) == empty)
					{
						main_board.set_board_value(2, 1, xPlayerTurn);
						if (main_board.value_at(2, 1) == X)
						{
							DrawX(sf::Color::Black, 705, 503);
						}
						else
						{
							DrawO(sf::Color::Black, 705, 503);
						}
						switchPlayer();
					}
				}
				else if (rectTopointCollsion(mouseX, mouseY, 202, 587, 195, 170))
				{
					if (main_board.value_at(0, 2) == empty)
					{
						main_board.set_board_value(0, 2, xPlayerTurn);
						if (main_board.value_at(0, 2) == X)
						{
							DrawX(sf::Color::Black, 305, 675);
						}
						else
						{
							DrawO(sf::Color::Black, 305, 675);
						}
						switchPlayer();
					}
				}
				else if (rectTopointCollsion(mouseX, mouseY, 405, 587, 195, 170))
				{
					if (main_board.value_at(1, 2) == empty)
					{
						main_board.set_board_value(1, 2, xPlayerTurn);
						if (main_board.value_at(1, 2) == X)
						{
							DrawX(sf::Color::Black, 508, 675);
						}
						else
						{
							DrawO(sf::Color::Black, 508, 675);
						}
						switchPlayer();
					}
				}
				else if (rectTopointCollsion(mouseX, mouseY, 602, 587, 195, 170))
				{
					if (main_board.value_at(2, 2) == empty) //assuming value at 2,2 is empty
					{
						main_board.set_board_value(2, 2, xPlayerTurn);
						if (main_board.value_at(2, 2) == X)
						{
							DrawX(sf::Color::Black, 705, 675); //this does work
						}
						else
						{
							DrawO(sf::Color::Black, 705, 675); 
						}
						switchPlayer();
					}
				}
			}
			std::cout << "X clicked : " << mouseButtonPressed->position.x << '\n';
			std::cout << "Y clicked : " << mouseButtonPressed->position.y << '\n';
		}

		if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
		{
			// Handle key presses inside the pollEvent loop
		}
	}
}

void Game::switchPlayer()
{
	xPlayerTurn = !xPlayerTurn;
}

bool Game::rectTopointCollsion(const float& pointX, const float& pointY,
							   const float& rectX, const float& rectY, const float& rectWidth, const float& rectHeight)
{
	return pointX > rectX && pointX < rectX + rectWidth &&
		pointY > rectY && pointY < rectY + rectHeight;
}

void Game::sRender()
{
	m_window.clear(sf::Color::White);

	switch(main_board.check_board_state())
	{
		case CONTINUE:
			m_window.draw(sprite);
			for(sf::Text &text : texts)
			{
				m_window.draw(text);
			}
			break;
		case DRAW:
			DrawText(sf::Color::Black, 100, 100, m_window.getSize().x / 2.0f, m_window.getSize().y / 2.0f - 100, "Draw");
			DrawRetry();
			std::cout << "RESULT: DRAW!" << std::endl;
			break;
		case XWIN:
			DrawText(sf::Color::Black, 100, 100, m_window.getSize().x / 2.0f, m_window.getSize().y / 2.0f - 100, "X WON!");
			DrawRetry();
			break;
		case OWIN:
			DrawText(sf::Color::Black, 100, 100, m_window.getSize().x / 2.0f, m_window.getSize().y / 2.0f - 100, "O WON!");
			DrawRetry();
			break;
	}

	m_window.display();
}
