#pragma once
#include <SFML/Graphics.hpp>
#include <AssetManager.h>
#include "Vector.h"
#include "Ihitable.h"
#include "InputManager.h"
#include "Config.h"
#include "Projectile.h"
#include <vector>



class Player : public Ihitable {
public:
	Player();
	~Player() override = default;

	void Update(float deltaTime, const InputManager& input, const sf::FloatRect& camBounds);
	void Draw(sf::RenderWindow& worldWindow) const;
	Vector GetPosition() const;
	int GetHealth() const;
	void TakeDamage(int damage) override;
	bool IsDead() const;
	void Reset();
	float GetRadius() const;
	bool TryProjectileHit(const Vector& targetPosition, float targetRadius);

private:

	float mMovementSpeed = PLAYER_MOVE_SPEED;
	int mHealth = PLAYER_MAX_HEALTH;
	float mFireTimer = PLAYER_FIRE_INTERVAL;

	Vector mPosition;
	sf::Vector2f mScreenPosition;
	sf::Sprite mPlayerSprite;	

	std::vector<Projectile> mProjectiles;

	float mHitStartTime = 0.f;
	float mHitDuration = PLAYER_HIT_DURATION;

	void HandleMovement(float deltaTime, const InputManager& input);
	void ClampToCamera(const sf::FloatRect& camBounds);
	void SyncSprites();

	void HandleShooting(float deltaTime);
	void UpdateProjectiles(float deltaTime, const sf::FloatRect& camBounds);



};