#include "Projectile.h"

Projectile::Projectile(const Vector& position, const Vector& direction, float speed)
    : mPosition(position), mDirection(direction), mSpeed(speed), mShape({ PROJECTILE_WIDTH, PROJECTILE_HEIGHT })
{
    mShape.setOrigin({
        PROJECTILE_WIDTH / 2.0f,
        PROJECTILE_HEIGHT / 2.0f
        });

    mShape.setFillColor(sf::Color::Yellow);

    SyncSprites();
}

void Projectile::Update(float deltaTime)
{
    mPosition.mX += mDirection.mX * mSpeed * deltaTime;
    mPosition.mY += mDirection.mY * mSpeed * deltaTime;

    SyncSprites();
}

void Projectile::SyncSprites()
{
    mShape.setPosition({mPosition.mX, mPosition.mY});
}

void Projectile::Draw(sf::RenderWindow& worldWindow) const
{
    worldWindow.draw(mShape);
}

Vector Projectile::GetPosition() const
{
    return mPosition;
}

bool Projectile::IsOutsideCamera(const sf::FloatRect& camBounds) const
{
    const sf::FloatRect bounds = mShape.getGlobalBounds();

    return

        bounds.position.x + bounds.size.x < camBounds.position.x ||

        bounds.position.x > camBounds.position.x + camBounds.size.x ||

        bounds.position.y + bounds.size.y < camBounds.position.y ||

        bounds.position.y > camBounds.position.y + camBounds.size.y;
    
}

sf::FloatRect Projectile::GetBounds() const
{
    return mShape.getGlobalBounds();
}