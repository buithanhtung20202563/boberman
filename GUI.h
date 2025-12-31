#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

#include "Player.h"
#include "Button.h"

class GUI:
	public sf::Drawable
{
private:
	virtual void draw(sf::RenderTarget & target, sf::RenderStates states) const;

public:
	GUI();
	~GUI();
	void Init(sf::Font* font, short textSize, int screenWidth, int screenHeight, bool* playAgain, bool* exit, bool* enterMenu);
	void UpdateStats(std::vector<Player*> * players, short mouseX, short mouseY);
	void UpdateStats(std::vector<Player*> * players, short mouseX, short mouseY, bool & playAgain, bool & exit, bool & enterMenu);
	void processEvents(sf::Vector2i mousePos, sf::Event::MouseButtonReleased* eventPointer);

private:
	int m_screenWidth;
	int m_screenHeight;

	std::unique_ptr<Button> m_returnToMenuButton;
	std::unique_ptr<Button> m_playAgainButton;
	std::unique_ptr<Button> m_exitButton;

	std::unique_ptr<sf::Texture> m_frameTexture;
	std::unique_ptr<sf::Sprite> m_frame;

	std::unique_ptr<sf::RectangleShape> rect;

	std::unique_ptr<sf::Text> m_winnerText;
	
	bool m_endOfGameMenuView;
	bool m_gameGUIView;

	bool* m_playAgain;
	bool* m_exit;
	bool* m_enterMenu;

	int m_whoWin;

	std::unique_ptr<sf::Text> m_playerOneLives;

	std::unique_ptr<sf::Text> m_playerSecondLives;

};

