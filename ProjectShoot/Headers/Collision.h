#pragma once
#include "Vector.h"

namespace Collision
{
    inline bool CircleCircle(
        const Vector& posA, float radiusA,
        const Vector& posB, float radiusB)
    {
        float dx = posA.mX - posB.mX;
        float dy = posA.mY - posB.mY;

        float distanceSquared = dx * dx + dy * dy;
        float radiusSum = radiusA + radiusB;

        return distanceSquared <= radiusSum * radiusSum;
    }


    inline bool CircleRectangle(const Vector& circlePos, float radius, const sf::FloatRect& rect)
    {
        float closestX = std::clamp(circlePos.mX, rect.position.x, rect.position.x + rect.size.x);

        float closestY = std::clamp(circlePos.mY, rect.position.y, rect.position.y + rect.size.y);

        float dx = circlePos.mX - closestX;
        float dy = circlePos.mY - closestY;

        return dx * dx + dy * dy <= radius * radius;
    }
}