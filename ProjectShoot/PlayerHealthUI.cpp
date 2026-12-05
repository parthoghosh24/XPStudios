#include <PlayerHealthUI.h>
#include <FontManager.h>
#include <Config.h>

PlayerHealthUI::PlayerHealthUI():
		mLabel(FontManager::GetInstance().GetFont(), "HEALTH: ", 36),
		mHealthValue(FontManager::GetInstance().GetFont(), "0 ", 36)
	{
		mLabel.setFillColor(sf::Color::White);
		mHealthValue.setFillColor(sf::Color::Yellow);

		const float margin = 50.0f;
		const float gap = 15.0f;

		// Right align health value to the screen.
		sf::FloatRect healthValueBounds = mHealthValue.getLocalBounds();
		mHealthValue.setPosition({ SCREEN_W - margin - (healthValueBounds.position.x + healthValueBounds.size.x), margin });

		//place label to left
		sf::FloatRect healthValueGlobal = mHealthValue.getGlobalBounds();
		sf::FloatRect labelBounds = mLabel.getLocalBounds();
		mLabel.setPosition({ healthValueGlobal.position.x - gap - (labelBounds.position.x + labelBounds.size.x), margin });
	}


void PlayerHealthUI::SetHealth(int health)
{
	mHealthValue.setString(std::to_string(health));
}

void PlayerHealthUI::Draw(sf::RenderWindow& window)
{
	window.draw(mLabel);
	window.draw(mHealthValue);
}
