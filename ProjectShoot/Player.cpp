#include "Player.h"

Player::Player() : mPosition(PLAYER_ORIPOS), mScreenPosition(PLAYER_ORIPOS),
				mPlayerSprite(AssetManager::GetInstance().GetTexture("Assets/Player/player.png", false))
				//, mEngineSprite(AssetManager::GetInstance().GetTexture("Assets/Player/playerEngine.png", false))
{
	sf::FloatRect bounds = mPlayerSprite.getLocalBounds();

	mPlayerSprite.setOrigin(bounds.position + bounds.size / 2.0f);

	SyncSprites();
}

void Player::HandleMovement(float deltaTime, const InputManager& input)
{
    Vector direction(0.0f, 0.0f);

    if (input.IsPressed(sf::Keyboard::Key::W))
        direction.mY -= 1.0f;

    if (input.IsPressed(sf::Keyboard::Key::S))
        direction.mY += 1.0f;

    if (input.IsPressed(sf::Keyboard::Key::A))
        direction.mX -= 1.0f;

    if (input.IsPressed(sf::Keyboard::Key::D))
        direction.mX += 1.0f;

    // Avoid normalizing a zero vector
    if (direction.mX == 0.0f && direction.mY == 0.0f)
        return;

    direction.normalize();
    direction.Scale(mMovementSpeed * deltaTime);

    mScreenPosition.x += direction.mX;
    mScreenPosition.y += direction.mY;
	
}

void Player::ClampToCamera(const sf::FloatRect& camBounds)
{
    mScreenPosition.x = std::clamp(mScreenPosition.x, PLAYER_RADIUS, camBounds.size.x - PLAYER_RADIUS);
    mScreenPosition.y = std::clamp(mScreenPosition.y, PLAYER_RADIUS, camBounds.size.y - PLAYER_RADIUS);
}

void Player::SyncSprites()
{
	mPlayerSprite.setPosition({ mPosition.mX,mPosition.mY });
}

void Player::Update(float deltaTime, const InputManager& input, const sf::FloatRect& camBounds)
{
    HandleMovement(deltaTime, input);
    ClampToCamera(camBounds);
    mPosition.mX = camBounds.position.x + mScreenPosition.x;
    mPosition.mY = camBounds.position.y + mScreenPosition.y;

    SyncSprites();
}

void Player::Draw(sf::RenderWindow& worldWindow) const
{
	worldWindow.draw(mPlayerSprite);
}

Vector Player::GetPosition() const
{
	return mPosition;
}

int Player::GetHealth() const
{
	return mHealth;
}

void Player::TakeDamage(int damage)
{
	if (damage > 0) {
		mHealth = std::max(0, mHealth - damage);
	}
}



