#include <GameManager.h>

void GameManager::Initialize()
{
	mTotalScore = 0;
}

void GameManager::UpdateScore(int score)
{
	mTotalScore += score;
}

int GameManager::GetScore() const
{
	return mTotalScore;
}

void GameManager::UpdateGameOver(bool gameOver)
{
	mGameOver = gameOver;
}

void GameManager::ResetScore()
{
	mTotalScore = 0;
}

bool GameManager::IsGameOver()
{
	return mGameOver;
}

