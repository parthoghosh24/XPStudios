#include <Enemy.h>
#include <AssetManager.h>
#include <cmath>
#include <random>

static std::mt19937 mRange{ std::random_device{}() }; // We don't need this to be created per instance

Enemy::Enemy(): mEnemySprite(AssetManager::GetInstance().GetTexture("Assets/Enemy/enemy.png", false)),
				mEnemyEngineSprite(AssetManager::GetInstance().GetTexture("Assets/Enemy/enemyEngine.png", false)),
				mEnemyDestroyedSprite(AssetManager::GetInstance().GetTexture("Assets/Enemy/enemyDestroyed.png", false)),
				mPosition(Vector(0.0f, 0.0f)),
				mHealth(ENEMY_MAX_HEALTH),
				mEnemySpeed(ENEMY_MOVE_SPEED),
				mEnemyEngineTimer(0.f)
{
	// Randomly choose between patterns
	std::uniform_int_distribution<int> dist(0, 1);
	mCurrentPattern = static_cast<Pattern>(dist(mRange));
	SetPosition(mPosition);

	//initalize with the first frame of the engine sprite
	mEnemyEngineSprite.setTextureRect({ { 0, 0 }, { ENGINE_FRAME_SIZE, ENGINE_FRAME_SIZE } });

	//initalize with the first frame of the destroyed sprite
	mEnemyDestroyedSprite.setTextureRect({ { 0, 0 }, { ENGINE_FRAME_SIZE, ENGINE_FRAME_SIZE } });


	// The ship and its engine thrusters needs to be flipped to down as it is facing upward in the actual PNG
	for (sf::Sprite* sprite: {&mEnemySprite, &mEnemyEngineSprite, &mEnemyDestroyedSprite})
	{
		// Find and set the origin to center
		sprite->setOrigin({ ENGINE_FRAME_SIZE / 2.f, ENGINE_FRAME_SIZE / 2.f });

		// Rotate 180 deg to make it point down.
		sprite->setRotation(sf::degrees(180.f));

		// Set position using ship's position
		sprite->setPosition({ mPosition.mX, mPosition.mY });
	}

	
}

void Enemy::Update(float deltaTime, Vector playerPos)
{
	if (mHealth <= 0)
	{
		if (mDestroyFinished)
		{
			return;
		}

		mEnemyDestroyTimer += deltaTime;

		while (mEnemyDestroyTimer >= ENEMY_DESTROY_FRAME_TIME)
		{
			mEnemyDestroyTimer -= ENEMY_DESTROY_FRAME_TIME;
			++mEnemyDestroyFrame; // simply increment because we are not rotating

			// we have reached the end
			if (mEnemyDestroyFrame >= ENEMY_DESTROY_FRAMES)
			{
				mEnemyDestroyFrame = ENEMY_DESTROY_FRAMES - 1;
				mDestroyFinished = true;
				break;
			}
			mEnemyDestroyedSprite.setTextureRect({ { mEnemyDestroyFrame * ENGINE_FRAME_SIZE, 0 }, {ENGINE_FRAME_SIZE, ENGINE_FRAME_SIZE} });
		}

		return;

	}

	mElapsed += deltaTime;
	mPosition.mY += deltaTime * mEnemySpeed;

	// count down mHitTime
	if (mHitStartTime > 0.0f)
	{
		mHitStartTime -= deltaTime;
	}

	// on mHitTime reset, reset the color
	if (mHitStartTime <= 0.0f)
	{
		mEnemySprite.setColor(sf::Color::White);
	}
	

	if (mCurrentPattern == Pattern::Sine)
	{
		// x = baseX + ampl * sin(mElapsed * freq)
		mPosition.mX = mBaseX + SINE_AMPLITUDE * std::sin(mElapsed * SINE_FREQUENCY);
	}
	else
	{
		// Straight line
		mPosition.mX = mBaseX;
	}

	SyncSprites();
	// Perform thruster flashing.
	// We have to cycle through all the images in the enemy engine sprite for this effect.

	mEnemyEngineTimer += deltaTime;

	if (mEnemyEngineTimer >= ENGINE_FRAME_TIME)
	{
		mEnemyEngineTimer -= ENGINE_FRAME_TIME;
		mEngineFrame = (mEngineFrame + 1) % ENGINE_FRAMES; // rotate through each frame in the image
		mEnemyEngineSprite.setTextureRect({ { mEngineFrame * ENGINE_FRAME_SIZE, 0 }, {ENGINE_FRAME_SIZE, ENGINE_FRAME_SIZE} });
	}	
	
	// HP DEBUG ONLY
	/*if (mElapsed >= 2.0f)
	{
		TakeDamage(ENEMY_MAX_HEALTH);
	}*/
}

void Enemy::Draw(sf::RenderWindow& worldWindow)
{

	// On enemy death, render the destoryed sprite
	if (mHealth <= 0)
	{
		if (!mDestroyFinished)
		{
			worldWindow.draw(mEnemyDestroyedSprite);
		}
		
		return;
	}


	// draw in this order
	// engine sprite
	// actual ship
	worldWindow.draw(mEnemyEngineSprite);
	worldWindow.draw(mEnemySprite);


	// Enemy hitbox debug tool
	sf::CircleShape hitbox(ENEMY_RADIUS);

	hitbox.setOrigin({ ENEMY_RADIUS, ENEMY_RADIUS });
	hitbox.setPosition({ mPosition.mX, mPosition.mY });

	hitbox.setFillColor(sf::Color::Transparent);
	hitbox.setOutlineColor(sf::Color::Red);
	hitbox.setOutlineThickness(-1.0f);
	worldWindow.draw(hitbox);

	
	
}

void Enemy::TakeDamage(int damage)
{
	if (damage > 0)
	{
		mHealth = std::max(0, mHealth - damage);
		// paint hit color
		mEnemySprite.setColor(sf::Color::Red);
		//start timer
		mHitStartTime = mHitDuration;
	}
	
	// onEnemy death, update score
	if (mHealth <= 0)
	{
		GameManager::GetInstance().UpdateScore(PLAYER_ATTACK_SCORE);
	}
}

sf::Vector2f Enemy::GetSize() const
{
	return mEnemySprite.getGlobalBounds().size;
}

void Enemy::SetPosition(const Vector& pos)
{
	mPosition = pos;
	mBaseX = pos.mX;
	SyncSprites();
}

bool Enemy::IsBelow(const sf::FloatRect& cam) const
{
	return mPosition.mY > cam.position.y + cam.size.y;
}

bool Enemy::IsFinished() const
{
	return IsDead() && mDestroyFinished;
}

void Enemy::SyncSprites()
{
	mEnemyEngineSprite.setPosition({ mPosition.mX, mPosition.mY });
	mEnemySprite.setPosition({ mPosition.mX, mPosition.mY });
	mEnemyDestroyedSprite.setPosition({ mPosition.mX, mPosition.mY });
}

int Enemy::GetHealth() const
{
	return mHealth;
}

bool Enemy::IsDead() const
{
	return mHealth <= 0;
}

Vector Enemy::GetPosition() const
{
	return mPosition;
}

float Enemy::GetRadius() const
{
	return ENEMY_RADIUS;
}