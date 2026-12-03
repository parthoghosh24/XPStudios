#pragma once

#include <SFML/Graphics.hpp>
#include "Vector.h"
#include "Config.h"

class Projectile
{
public:
    Projectile(const Vector& position, const Vector& direction, float speed);

    void Update(float deltaTime);
    void Draw(sf::RenderWindow& worldWindow) const;

    Vector GetPosition() const;

    bool IsOutsideCamera(const sf::FloatRect& camBounds) const;
    sf::FloatRect GetBounds() const;

private:
    Vector mPosition;
    Vector mDirection;
    float mSpeed;

    sf::RectangleShape mShape;

    void SyncSprites();
};