#include "Button.h"
#include <iostream>

Button::Button(sf::Vector2f position, sf::Vector2i size, std::string pressTexture_src, std::string unpressTexture_src, std::string text)
{
	m_position = position;
	m_size = size;
	
	if (!m_pressTexture.loadFromFile(pressTexture_src))
	{
		std::cerr << "[!] Cannot load resource: '" << pressTexture_src << "'" << std::endl;
	}
	if (!m_unpressTexture.loadFromFile(unpressTexture_src))
	{
		std::cerr << "[!] Cannot load resource: '" << unpressTexture_src << "'" << std::endl;
	}

	m_pressSprite = std::make_unique<sf::Sprite>(m_pressTexture);
	m_unpressSprite = std::make_unique<sf::Sprite>(m_unpressTexture);

	m_pressSprite->setScale(sf::Vector2f((float)size.x / (float)m_pressTexture.getSize().x, (float)size.y / (float)m_pressTexture.getSize().y));
	m_unpressSprite->setScale(sf::Vector2f((float)size.x / (float)m_pressTexture.getSize().x, (float)size.y / (float)m_pressTexture.getSize().y));
	if (!m_font.openFromFile("data/ahronbd.ttf"))
	{
		std::cerr << "[!] Cannot load resource: 'data/ahronbd.ttf'" << std::endl;
	}

	m_text = std::make_unique<sf::Text>(m_font);

    m_text->setFillColor(sf::Color(0.f,107,139));

	m_pressSprite->setPosition(position);
	m_unpressSprite->setPosition(position);

	sf::FloatRect textRect = m_text->getLocalBounds();
	m_text->setOrigin(sf::Vector2f(textRect.getCenter().x, textRect.getCenter().y));
	m_text->setPosition(sf::Vector2f((position.x + size.x/2.f), position.y + size.y / 4));
}

Button::~Button()
{
}

bool Button::Check(sf::Vector2i mousePosition)
{
	if (mousePosition.x > m_position.x && mousePosition.x < m_position.x + m_size.x)
	{
		if (mousePosition.y > m_position.y && mousePosition.y < m_position.y + m_size.y)
		{
			return true;
		}
		else return false;
	}
	else return false;
}

void Button::DoAction()
{
}

void Button::Update(sf::Vector2i mousePosition, bool buttonPressed)
{
	if (Check(mousePosition) && buttonPressed) m_press = true;
	else if (Check(mousePosition) && !buttonPressed)
	{
		m_press = false;
		DoAction();
	}
	else m_press = false;
}

sf::Sprite* Button::GetSpritePointer()
{
	if (m_press) return m_pressSprite.get();
	else return m_unpressSprite.get();
}

sf::Text* Button::GetTextPointer()
{
	return m_text.get();
}


