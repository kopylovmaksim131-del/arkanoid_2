#include "Snake.h"
#include <assert.h>
#include "GameSettings.h"
#include "Sprite.h"

namespace ArkanoidGame
{
	sf::Texture* Platform::texture = nullptr;
	sf::Texture* Ball::texture = nullptr;
	sf::Texture* Block::texture = nullptr;
	
	void Platform::LoadTexture()
	{
		texture = new sf::Texture();
		assert(texture->loadFromFile(TEXTURES_PATH + "Platform.png"));
	}

	void Platform::Init()
	{
		InitSprite(sprite, PLATFORM_WIDTH, PLATFORM_HIGHT, *texture);
		sprite.setPosition(pos.x, pos.y);
		speed = INITIAL_SPEED;
	}

	void Platform::Update(float timeDelta)
	{
		float shift = speed * timeDelta;
		const sf::Vector2f newDirection = Platform::GetPlatformDirectionVector(direction) * shift / PLATFORM_WIDTH;
		sprite.setPosition(sprite.getPosition() + newDirection);
	}

	void Platform::SetDirection(PlatformDirection dir)
	{
		direction = dir;
	}

	sf::Vector2f Platform::GetPlatformDirectionVector(PlatformDirection direction)
	{
		sf::Vector2f result;

		switch (direction)
		{
		case PlatformDirection::Right:
		{
			result = { PLATFORM_WIDTH, 0.f };
			break;
		}
		case PlatformDirection::Left:
		{
			result = { -PLATFORM_WIDTH, 0.f };
			break;
		}
		}

		return result;
	}

	void Platform::Draw(sf::RenderWindow& window)
	{
		window.draw(sprite);
	}

	void Ball::LoadTexture()
	{
		texture = new sf::Texture();
		assert(texture->loadFromFile(TEXTURES_PATH + "Ball.png"));
	}

	void Ball::Init()
	{
		InitSprite(sprite, BALL_SIZE, BALL_SIZE, *texture);
		sprite.setPosition(pos.x, pos.y);
		speed = INITIAL_SPEED;
	}

	void Ball::Update(float timeDelta)
	{
		float shift = speed * timeDelta;
		const sf::Vector2f newDirection = speedVector * shift / BALL_SIZE;
		sprite.setPosition(sprite.getPosition() + newDirection);
	}

	void Ball::SetDirection(PlatformDirection dir)
	{
		direction = dir;
	}

	sf::Vector2f Ball::GetBallDirectionVector(PlatformDirection direction)
	{
		sf::Vector2f result;

		switch (direction)
		{
		case PlatformDirection::Right:
		{
			result = { BALL_SIZE, 0.f };
			break;
		}
		case PlatformDirection::Left:
		{
			result = { -BALL_SIZE, 0.f };
			break;
		}
		}

		return result;
	}

	sf::Vector2f Ball::GetSpeedVector()
	{
		return speedVector;
	}

	void Ball::SetSpeedVector(const sf::Vector2f& v)
	{
		speedVector.x = v.x;
		speedVector.y = v.y;
	}

	void Ball::Draw(sf::RenderWindow& window)
	{
		window.draw(sprite);
	}

	void Block::LoadTexture()
	{
		texture = new sf::Texture();
		assert(texture->loadFromFile(TEXTURES_PATH + "Block.png"));
	}

	Block::Block(const sf::Vector2f& blockPosition)
	{
		InitSprite(sprite, BLOCK_WIDTH, BLOCK_HIGHT, *texture);
		sprite.setPosition(blockPosition.x, blockPosition.y);
	}

	void Block::Draw(sf::RenderWindow& window)
	{
		window.draw(sprite);
	}

	void Block::Init()
	{

	}

	void Block::Update(float timeDelta)
	{

	}
}
