#pragma once
#include <SFML/Graphics.hpp>
class PlayerHealthUI
{
public:
	PlayerHealthUI();
	PlayerHealthUI(const PlayerHealthUI&) = delete; // copy const not allowed
	PlayerHealthUI& operator=(const PlayerHealthUI&) = delete; // copy assignment operator not allowed

	void SetHealth(int health);

	void Draw(sf::RenderWindow& window);

private:
	sf::Text mLabel;
	sf::Text mHealthValue;
};
