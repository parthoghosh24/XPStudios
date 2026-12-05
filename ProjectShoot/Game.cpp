#include <Game.h>
#include <AssetManager.h>


Game::Game() : 
	mWindow(sf::VideoMode({ SCREEN_W, SCREEN_H }), "Space Aces", sf::Style::Titlebar | sf::Style::Close), 
	mCamera({static_cast<float>(SCREEN_W), static_cast<float>(SCREEN_H)}, CAM_SCROLL_SPEED),
	mCurrentState(State::MainMenu),
	mMainMenu({ static_cast<float>(SCREEN_W), static_cast<float>(SCREEN_H) })

{
	EnemySpawner::GetInstance().Initialize();
}

void Game::Run()
{
	// Setting the fps - default is 60.
	mWindow.setFramerateLimit(FPS);

	// This is required to calculate the deltaTime similar to Unity
	sf::Clock deltaClock;

	// Run the windowing logic and game loop from SFML here
	while (mWindow.isOpen())
	{		
		float deltaTime = deltaClock.restart().asSeconds();
		HandleEvents();
		Update(deltaTime);
		
		Render();
	}
}

void Game::HandleEvents()
{
	while (const std::optional event = mWindow.pollEvent())
	{		
		if (event->is<sf::Event::Closed>())
		{
			// Close windows
			mWindow.close();			
		}
	}

}

void Game::Update(float deltaTime)
{

	if (GameManager::GetInstance().IsGameOver())
	{
		ResetGame();
		mCurrentState = State::MainMenu;
		return;
	}
	// Get focus for the input to work
	mInputManager.Update(mWindow.hasFocus());

	//Switch between states
	if (mCurrentState == State::MainMenu)
	{
		switch (mMainMenu.Update(mInputManager))
		{
		case MenuAction::Start:
			// Play the actual game
			ResetGame();
			mCurrentState = State::Game;
			break;
		case MenuAction::Exit:
			// exit the game
			mWindow.close();
			break;
		default:
			break;
		}

		// This ensures the worlds stays frozen for the menu
		return;
	}

	// Gameplay Update
	mCamera.Update(deltaTime);

	// this give you the boundaries of the camera
	const sf::FloatRect camBounds = mCamera.GetCameraBoundaries();
	// update player
	mPlayer.Update(deltaTime, mInputManager, camBounds);

	// HP DEBUG ONLY
	if (mInputManager.WasPressed(sf::Keyboard::Key::H))
	{
		mPlayer.TakeDamage(10);

		LOG_LN("Player HP: " << mPlayer.GetHealth());
	}

	// GameManager get score here
	mScoreUI.SetScore(GameManager::GetInstance().GetScore());

	// Set player health;
	mPlayerHealthUI.SetHealth(mPlayer.GetHealth());
	
	EnemySpawner::GetInstance().Update(deltaTime, mCamera.GetCameraBoundaries(), mPlayer);

	if (mPlayer.IsDead())
	{
		// TODO: GAMEOVER PAGE. Now it goes back to MainMenu. 
		// I add reset method for camera, player, and updated Enemy Initialize().
		// You can just reuse MenuAction::Start, but if you created a new button for restart, remember to call ResetGame();.
		mCurrentState = State::MainMenu;
		return;
	}
	
}

void Game::Render()
{
	mWindow.clear(sf::Color::Black);

	if (mCurrentState == State::MainMenu)
	{
		Camera::ResetToDefault(mWindow);
		mMainMenu.Draw(mWindow);
	}
	else
	{
		mCamera.ApplyToWorld(mWindow);
		sf::Sprite bgSprite(AssetManager::GetInstance().GetTexture("Assets/Background/bg.png", true));

		sf::FloatRect cameraBoundaries = mCamera.GetCameraBoundaries();

		int top = static_cast<int>(std::floor(cameraBoundaries.position.y)); // get the top

		// Pinning background sprite to top
		bgSprite.setPosition({ cameraBoundaries.position.x, static_cast<float>(top) });

		// and scroll the texture
		bgSprite.setTextureRect({ {0, top}, {SCREEN_W, SCREEN_H} });
		mWindow.draw(bgSprite);

		if (!mPlayer.IsDead())
		{
			mPlayer.Draw(mWindow);
		}
		
		EnemySpawner::GetInstance().Draw(mWindow);

		Camera::ResetToDefault(mWindow);
		//Render score ui
		mScoreUI.Draw(mWindow);
		mPlayerHealthUI.Draw(mWindow);
	}	
	mWindow.display();

}

void Game::ResetGame()
{
	mCamera.Reset();

	mPlayer.Reset();

	EnemySpawner::GetInstance().Initialize();

	GameManager::GetInstance().UpdateGameOver(false);
	GameManager::GetInstance().ResetScore();

	mScore = 0;
	mScoreUI.SetScore(mScore);
}
