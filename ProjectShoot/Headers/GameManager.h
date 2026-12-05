#pragma once

class GameManager
{
	GameManager() = default;
	int mTotalScore;
	bool mGameOver = false;

public:

	GameManager(const GameManager&) = delete; // copy constructor not allowed
	GameManager& operator=(const GameManager&) = delete; // No assignment operator allowed

	static GameManager& GetInstance() {
		static GameManager instance;
		return instance;
	}

	void Initialize();

	void UpdateScore(int score);

	int GetScore() const;

	void UpdateGameOver(bool gameOver);

	void ResetScore();

	bool IsGameOver();

};
