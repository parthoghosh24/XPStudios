#include "Player.h"
#include "Collision.h"  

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

void Player::HandleShooting(float deltaTime)
{
    mFireTimer += deltaTime;

    if (mFireTimer >= PLAYER_FIRE_INTERVAL)
    {
        mFireTimer -= PLAYER_FIRE_INTERVAL;

        Vector spawnPosition(mPosition.mX, mPosition.mY - PLAYER_RADIUS);

        mProjectiles.emplace_back(spawnPosition, Vector(0.0f, -1.0f), PLAYER_PROJECTILE_SPEED);
    }
}

void Player::UpdateProjectiles(float deltaTime, const sf::FloatRect& camBounds)
{
    for (Projectile& projectile : mProjectiles)
    {
        projectile.Update(deltaTime);
    }

    mProjectiles.erase(std::remove_if(mProjectiles.begin(), mProjectiles.end(), [&](const Projectile& projectile)
        {
            return projectile.IsOutsideCamera(camBounds);
        }
    ),
        mProjectiles.end()
    );
}

void Player::Update(float deltaTime, const InputManager& input, const sf::FloatRect& camBounds)
{
    // count down mHitTime
    if (mHitStartTime > 0.0f)
    {
        mHitStartTime -= deltaTime;
    }

    // on mHitTime reset, reset the color
    if (mHitStartTime <= 0.0f)
    {
        mPlayerSprite.setColor(sf::Color::White);
    }

    HandleMovement(deltaTime, input);
    ClampToCamera(camBounds);
    mPosition.mX = camBounds.position.x + mScreenPosition.x;
    mPosition.mY = camBounds.position.y + mScreenPosition.y;

    SyncSprites();

    // Projectile system
    UpdateProjectiles(deltaTime, camBounds);
    HandleShooting(deltaTime);
}

void Player::Draw(sf::RenderWindow& worldWindow) const
{
    
    for (const Projectile& projectile : mProjectiles)
    {
        projectile.Draw(worldWindow);
    }

    worldWindow.draw(mPlayerSprite);

    sf::CircleShape hitbox(PLAYER_RADIUS);

    hitbox.setOrigin({ PLAYER_RADIUS, PLAYER_RADIUS });
    hitbox.setPosition({ mPosition.mX, mPosition.mY });

    hitbox.setFillColor(sf::Color::Transparent);
    hitbox.setOutlineColor(sf::Color::Green);
    hitbox.setOutlineThickness(-1.0f);
	worldWindow.draw(hitbox);

    

    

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

        // paint hit color
        mPlayerSprite.setColor(sf::Color::Red);
        //start timer
        mHitStartTime = mHitDuration;
	}
}

bool Player::IsDead() const
{
    return mHealth <= 0;
}

void Player::Reset()
{
    mHealth = PLAYER_MAX_HEALTH;

    mPosition = Vector(PLAYER_ORIPOS);
    mScreenPosition = sf::Vector2f(PLAYER_ORIPOS);

    mProjectiles.clear();
    mFireTimer = PLAYER_FIRE_INTERVAL;

    SyncSprites();
}

float Player::GetRadius() const
{
    return PLAYER_RADIUS;
}

bool Player::TryProjectileHit(const Vector& targetPosition, float targetRadius)
{
        
    for (auto it = mProjectiles.begin(); it != mProjectiles.end(); ++it)
    {
        if (Collision::CircleRectangle(targetPosition, targetRadius, it->GetBounds()))
        {
            mProjectiles.erase(it);

            return true;
        }
    }

    return false;
}
