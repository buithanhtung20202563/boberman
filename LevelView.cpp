#include "LevelView.h"

LevelView::LevelView()
{
}

LevelView::~LevelView()
{
}

void LevelView::SetLevel(Level *level, TextureAtlas *atlas)
{
	m_atlas = atlas;
	int tileSize = static_cast<int>(atlas->GetCellSizeX());
	TILE_SIZE = tileSize;
	m_data.resize(level->GetHeight());
	for (int y = 0; y < level->GetHeight(); ++y)
	{
		m_data[y].reserve(level->GetWidth());
		for (int x = 0; x < level->GetWidth(); ++x)
		{
			m_data[y].emplace_back(std::make_unique<sf::Sprite>(m_atlas->CreateSpriteByIndex(static_cast<int>(level->GetTile(x, y)))));
			m_data[y][x]->setPosition(sf::Vector2f(static_cast<float>(x * tileSize), static_cast<float>(y * tileSize)));
		}
	}
}

void LevelView::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
	for (int y = 0; y < static_cast<int>(m_data.size()); ++y)
	{
		for (int x = 0; x < static_cast<int>(m_data[0].size()); ++x)
		{
			target.draw(*m_data[y][x]);
		}
	}
}

void LevelView::ChangeTileTexture(size_t x, size_t y, TT::TileType tileNumber)
{
	if (m_data[y][x])
		m_atlas->SetSpriteTextureByIndex(*m_data[y][x], static_cast<int>(tileNumber));
}
