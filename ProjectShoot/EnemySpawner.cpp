#include "EnemySpawner.h"
#include "Collision.h"

void EnemySpawner::Initialize()
{
	// Ensure there are no Enemies added
	mEnemies.clear();

	// We start spawning
	mCurrentState = State::Spawning;

	mTimer = ENEMY_SPAWN_INTERVAL;

	mSpawnedInWave = 0;
	mSpawnedTotal = 0;
}

void EnemySpawner::Update(float deltaTime, const sf::FloatRect& camBounds, Player& player)
{
	
	mTimer += deltaTime;

	// switch between various states for enemy spawnning
	switch (mCurrentState)
	{
	case State::Spawning:
		// Do everything if we are in the spawn interval
		if (mTimer >= ENEMY_SPAWN_INTERVAL)
		{
			// Reduce the enemy spawn interval from timer
			mTimer -= ENEMY_SPAWN_INTERVAL;

			// Spawn enemy within bounds
			SpawnEnemy(camBounds);

			// increment the spawned in wave count
			mSpawnedInWave++;

			// increment total spawned count
			mSpawnedTotal++;

			// We have reached the max
			if (mSpawnedTotal >= TOTAL_ENEMIES)
			{
				// We are done spawning all enemies
				mCurrentState = State::Done;
			}
			else if (mSpawnedInWave >= ENEMIES_PER_WAVE)
			{
				// reset in wave spawn count
				mSpawnedInWave = 0;

				// reset the timer
				mTimer = 0.f;

				//move to waiting state
				mCurrentState = State::Waiting;
			}

		}
		break;

	case State::Waiting:
		// Wait if we are in delay
		if (mTimer >= ENEMY_SPAWN_DELAY)
		{
			// switch to spawn interval
			mTimer = ENEMY_SPAWN_INTERVAL;

			// switch to spawnning again
			mCurrentState = State::Spawning;
		}
		break;

	case State::Done:
		// TODO: We would be most probably call the end game from here
		break;
	}

	// Loop through all enemies and update them
	for (Enemy& enemy : mEnemies)
	{
		
		
			enemy.Update(deltaTime, player.GetPosition());
		
	}

	HandleCollisions(player);

	// Removing enemies once they have gone past the cam bounds - https://stackoverflow.com/questions/39019806/using-erase-remove-if-idiom
	mEnemies.erase(std::remove_if(mEnemies.begin(), mEnemies.end(), [&](const Enemy& enemy) {return  enemy.IsFinished() || enemy.IsBelow(camBounds); }), mEnemies.end());

	// no enemies left
	if (mEnemies.size() <= 0)
	{
		GameManager::GetInstance().UpdateGameOver(true);
		return;
	}


}

void EnemySpawner::Draw(sf::RenderWindow& worldWindow)
{
	for (Enemy& enemy : mEnemies)
	{
		enemy.Draw(worldWindow);
	}
}

void EnemySpawner::SpawnEnemy(const sf::FloatRect& camBounds)
{
	Enemy& enemy = mEnemies.emplace_back();
	sf::Vector2f enemySize = enemy.GetSize();

	// Computing random float x for enemy  using uniform real distribution
	// The value is generated in a way that x lies between the camera bounds while adjusting for enemy's size. This way
	// we ensure they don't get rendered half clipped or something. 
	std::uniform_real_distribution<float> xDist(camBounds.position.x, camBounds.position.x + camBounds.size.x - enemySize.x);

	enemy.SetPosition(Vector(xDist(mRange), camBounds.position.y - enemySize.y));

}

void EnemySpawner::HandleCollisions(Player& player)
{
	for (Enemy& enemy : mEnemies)
	{
		if (player.IsDead())
			break;

		if (enemy.IsDead())
			continue;

		// Projectile and enemy collision
		while (!enemy.IsDead() && player.TryProjectileHit(enemy.GetPosition(), enemy.GetRadius()))
		{			
			enemy.TakeDamage(PLAYER_PROJECTILE_DAMAGE);			
		}
		// Do not check contact collision for dead enemies
		if (enemy.IsDead())
			continue;

		// Player and enemy collision
		bool collided = Collision::CircleCircle(player.GetPosition(), player.GetRadius(), 
												enemy.GetPosition(), enemy.GetRadius());
		if (collided)
		{
			player.TakeDamage(ENEMY_CONTACT_DAMAGE);

			
			// Remove the enemy on contact
			enemy.TakeDamage(enemy.GetHealth());
			GameManager::GetInstance().UpdateScore(PLAYER_ATTACK_SCORE);
		}
	}
}