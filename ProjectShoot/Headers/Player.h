#pragma once
#include <SFML/Graphics.hpp>
#include "Vector.h"
#include "Ihitable.h"
#include "InputManager.h"
#include "Config.h"
#include <AssetManager.h>



class Player : public Ihitable {
public:
	Player();
	~Player() override = default;

	void Update(float deltaTime, const InputManager& input, const sf::FloatRect& camBounds);
	void Draw(sf::RenderWindow& worldWindow) const;
	Vector GetPosition() const;
	int GetHealth() const;
	void TakeDamage(int damage) override;

private:
	Vector mPosition;
	sf::Vector2f mScreenPosition;

	float mMovementSpeed = PLAYER_MOVE_SPEED;
	int mHealth = PLAYER_MAX_HEALTH;

	sf::Sprite mPlayerSprite;
	//sf::Sprite mEngineSprite;

	void HandleMovement(float deltaTime, const InputManager& input);
	void ClampToCamera(const sf::FloatRect& camBounds);
	void SyncSprites();

};