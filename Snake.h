#pragma once
#include <SFML/Graphics.hpp>
#include "GameSettings.h"
#include "Sprite.h"
#include "GameObject.h"
#include <list>
#include <array>

namespace ArkanoidGame
{
	enum class SnakeDirection
	{
		Up = 0,
		Right,
		Down,
		Left
	};

	enum class PlatformDirection
	{
		Right = 0,
		Left
	};

	class Platform : public GameObject
	{
	public:
		void Init() override;
		void Update(float timeDelta) override;
		void Draw(sf::RenderWindow& window) override;

		void SetDirection(PlatformDirection dir);
		static sf::Texture* texture;
		static void LoadTexture();
		static sf::Vector2f GetPlatformDirectionVector(PlatformDirection dir);

	private:
		float speed = 0.f; 
		PlatformDirection direction = PlatformDirection::Right;
		sf::Vector2f pos { SCREEN_WIDTH / 2.f, SCREEN_HEGHT - 20.f };
	};

	class Block : public GameObject
	{
	public:
		Block(const sf::Vector2f& blockPosition);

		void Init() override;
		void Update(float timeDelta) override;
		void Draw(sf::RenderWindow& window) override;

		static sf::Texture* texture;
		static void LoadTexture();

	};

	class Ball : public GameObject
	{
	public:
		void Init() override;
		void Draw(sf::RenderWindow& window) override;
		void Update(float timeDelta) override;

		static sf::Texture* texture;
		static void LoadTexture();

		void SetDirection(PlatformDirection dir);
		void SetSpeedVector(const sf::Vector2f& v);
		static sf::Vector2f GetBallDirectionVector(PlatformDirection dir);
		sf::Vector2f GetSpeedVector();
		
		float speed = 0.f;

	private:
		PlatformDirection direction = PlatformDirection::Right;
		sf::Vector2f pos{ SCREEN_WIDTH / 2.f, SCREEN_HEGHT - 20.f - BALL_SIZE / 2.f - PLATFORM_HIGHT / 2.f};
		sf::Vector2f speedVector{0.f, 0.f};
	};
}
