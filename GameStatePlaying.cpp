#include "GameStatePlaying.h"
#include "Application.h"
#include "Game.h"
#include "Text.h"
#include <assert.h>
#include <sstream>

namespace ArkanoidGame
{
	void GameStatePlayingData::Init()
	{	
		assert(font.loadFromFile(FONTS_PATH + "Roboto-Regular.ttf"));
		assert(eatAppleSoundBuffer.loadFromFile(SOUNDS_PATH + "AppleEat.wav"));
		assert(gameOverSoundBuffer.loadFromFile(SOUNDS_PATH + "Death.wav"));
		assert(gameWinSoundBuffer.loadFromFile(SOUNDS_PATH + "WinSound.wav"));
		Platform::LoadTexture();
		Ball::LoadTexture();
		Block::LoadTexture();

		gameObjects.emplace_back(std::make_shared<Platform>());
		gameObjects.emplace_back(std::make_shared<Ball>());

		for (auto&& object : gameObjects)
		{
			object->Init();
		}

		for (int row = 0; row < 3; row++)
		{
			for (int col = 0; col < 10; col++)
			{
				gameObjects.emplace_back(std::make_shared<Block>(sf::Vector2f{ PLATFORM_WIDTH / 2.f + PLATFORM_WIDTH * col, PLATFORM_HIGHT / 2 + PLATFORM_HIGHT * row }));
			}
		}

		background.setSize(sf::Vector2f(SCREEN_WIDTH, SCREEN_HEGHT));
		background.setPosition(0.f, 0.f);
		background.setFillColor(sf::Color(0, 200, 0));

		eatAppleSound.setBuffer(eatAppleSoundBuffer);
		gameOverSound.setBuffer(gameOverSoundBuffer);
		gameWinSound.setBuffer(gameWinSoundBuffer);
	}

	void GameStatePlayingData::HandleWindowEvent(const sf::Event& event)
	{
		if (event.type == sf::Event::KeyPressed)
		{
			if (event.key.code == sf::Keyboard::Escape)
			{
				Application::Instance().GetGame().PushGameState(GameStateType::ExitDialog, false);
			}
		}
	}

	void GameStatePlayingData::Update(float timeDelta)
	{
		Platform* platform = (Platform*)gameObjects[0].get();
		Ball* ball = (Ball*)gameObjects[1].get();

		bool isGameFinished = false;

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
		{
			platform->SetDirection(PlatformDirection::Right);
			platform->Update(timeDelta);
			if (!isGameStart)
			{
				ball->SetDirection(PlatformDirection::Right);
				ball->SetSpeedVector(Ball::GetBallDirectionVector(PlatformDirection::Right));
				ball->Update(timeDelta);
			}
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
		{
			platform->SetDirection(PlatformDirection::Left);
			platform->Update(timeDelta);
			if (!isGameStart)
			{
				ball->SetDirection(PlatformDirection::Left);
				ball->SetSpeedVector(Ball::GetBallDirectionVector(PlatformDirection::Left));
				ball->Update(timeDelta);
			}
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
		{
			if (!isGameStart)
			{
				isGameStart = true;
				ball->SetSpeedVector(sf::Vector2f{ 200.f, -200.f });
				ball->speed = BALL_SPEED;
			}
		}

		if (isGameStart)
		{
			ball->Update(timeDelta);

			sf::Vector2f ballVec = ball->GetSpeedVector();

			sf::Vector2f ballPos = ball->GetPosition();

			if (ball->GetPosition().x <= 0 || ball->GetPosition().x >= SCREEN_WIDTH)
			{
				ball->SetSpeedVector(sf::Vector2f{ -ballVec.x, ballVec.y });
			}
			else if (ball->GetPosition().y <= 0)
			{
				ball->SetSpeedVector(sf::Vector2f{ ballVec.x, -ballVec.y });
			}
			else if (ball->GetPosition().y >= SCREEN_HEGHT)
			{
				isGameFinished = true;
			}
			else if (fabs(ballPos.x - platform->GetPosition().x) <= (PLATFORM_WIDTH / 2.f) + (BALL_SIZE / 2.f) &&
				fabs(ballPos.y - platform->GetPosition().y) <= (PLATFORM_HIGHT / 2.f) + (BALL_SIZE / 2.f))
			{
				ball->SetSpeedVector(sf::Vector2f{ (ballPos.x - platform->GetPosition().x) * 4.f, -ballVec.y });
			}

			for (int i = 2; i < gameObjects.size(); )
			{
				sf::Vector2f blockPos = gameObjects[i]->GetPosition();
				if (fabs(ballPos.x - blockPos.x) <= (BLOCK_WIDTH / 2.f) + (BALL_SIZE / 2.f) &&
					fabs(ballPos.y - blockPos.y) <= (BLOCK_HIGHT / 2.f) + (BALL_SIZE / 2.f))
				{
					gameObjects.erase(gameObjects.begin() + i);
					ball->SetSpeedVector(sf::Vector2f{ ballVec.x, -ballVec.y });
					break;
				}
				else
				{
					i++;
				}
			}

		}
		
		if (isGameFinished) 
		{
			gameOverSound.play();
			isGameStart = false;
			Application::Instance().GetGame().PushGameState(GameStateType::GameOver, false);
		}
		else if (gameObjects.size() == 2)
		{
			gameWinSound.play();
			isGameStart = false;
			Application::Instance().GetGame().PushGameState(GameStateType::GameWin, false);
		}
	}

	void GameStatePlayingData::Draw(sf::RenderWindow& window)
	{
		window.draw(background);
		
		for (auto&& object : gameObjects)
		{
			object->Draw(window);
		}
	}
}
