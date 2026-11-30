#include "Objects.h"
#include "Game.h"
#include <math.h>

void Player::Reset()
{
	pos      = VEC2(cfg::SCREEN_W * 0.5f, cfg::SCREEN_H - 100.0f);
	hp       = cfg::PLAYER_HP;
	invTimer = 0.0f;
	age      = 0.0f;
}

void Player::Update(float dt, const KEYCODE* key)
{
	age += dt;
	if(invTimer > 0.0f)
		invTimer -= dt;

	float dx = 0.0f, dy = 0.0f;
	if(Input::Held(key, VK_LEFT)  || Input::Held(key, 'A')) dx -= 1.0f;
	if(Input::Held(key, VK_RIGHT) || Input::Held(key, 'D')) dx += 1.0f;
	if(Input::Held(key, VK_UP)    || Input::Held(key, 'W')) dy -= 1.0f;
	if(Input::Held(key, VK_DOWN)  || Input::Held(key, 'S')) dy += 1.0f;

	if(dx != 0.0f && dy != 0.0f)
	{
		dx *= 0.7071f;
		dy *= 0.7071f;
	}

	pos.x += dx * cfg::PLAYER_SPEED * dt;
	pos.y += dy * cfg::PLAYER_SPEED * dt;

	if(pos.x < 32.0f)                      pos.x = 32.0f;
	if(pos.x > cfg::SCREEN_W - 32.0f)      pos.x = cfg::SCREEN_W - 32.0f;
	if(pos.y < 60.0f)                      pos.y = 60.0f;
	if(pos.y > cfg::SCREEN_H - 50.0f)      pos.y = cfg::SCREEN_H - 50.0f;
}

void Player::Draw(Game& game)
{
	DWORD color = 0xFFFFFFFF;
	if(invTimer > 0.0f && (int(invTimer * 14.0f) % 2) == 0)
		color = 0x55FFFFFF;

	game.Draw(game.animPlayer, game.animPlayer.FrameAt(age), pos.x, pos.y, 1.0f, 0.0f, color);
}

bool Player::Hit()
{
	if(invTimer > 0.0f)
		return false;
	--hp;
	invTimer = cfg::INVINCIBLE_TIME;
	return true;
}

Meteor::Meteor(float x, float y, float vx, float vy, int variant, float scale)
	: GameObject(x, y, 26.0f * scale * 0.85f)
	, m_variant(variant)
	, m_scale(scale)
{
	vel.x  = vx;
	vel.y  = vy;
	m_spin = ((variant % 2) ? 1.0f : -1.0f) * (1.0f + scale);
}

void Meteor::Update(float dt, Game& game)
{
	(void)game;
	age     += dt;
	pos.x   += vel.x * dt;
	pos.y   += vel.y * dt;
	m_angle += m_spin * dt;

	if(pos.y > cfg::SCREEN_H + 100.0f || pos.y < -220.0f ||
	   pos.x < -140.0f || pos.x > cfg::SCREEN_W + 140.0f)
		alive = false;
}

void Meteor::Draw(Game& game)
{
	game.Draw(game.animMeteor, m_variant, pos.x, pos.y, m_scale, m_angle);
}

Coin::Coin(float x, float y)
	: GameObject(x, y, 14.0f)
	, m_baseX(x)
{
	vel.y = 110.0f;
}

void Coin::Update(float dt, Game& game)
{
	(void)game;
	age   += dt;
	pos.y += vel.y * dt;
	pos.x  = m_baseX + sinf(age * 3.0f) * 22.0f;

	if(pos.y > cfg::SCREEN_H + 40.0f)
		alive = false;
}

void Coin::Draw(Game& game)
{
	game.Draw(game.animCoin, game.animCoin.FrameAt(age), pos.x, pos.y, 1.2f);
}

Comet::Comet(float x, float y)
	: GameObject(x, y, 18.0f)
	, m_speed(125.0f)
	, m_life(7.0f)
{
	vel.x = 0.0f;
	vel.y = 80.0f;
}

void Comet::Update(float dt, Game& game)
{
	age    += dt;
	m_life -= dt;

	float dx  = game.GetPlayer().pos.x - pos.x;
	float dy  = game.GetPlayer().pos.y - pos.y;
	float len = sqrtf(dx * dx + dy * dy);
	if(len > 1.0f)
	{
		dx /= len;
		dy /= len;
	}
	vel.x += (dx * m_speed - vel.x) * 1.6f * dt;
	vel.y += (dy * m_speed - vel.y) * 1.6f * dt;

	pos.x += vel.x * dt;
	pos.y += vel.y * dt;

	if(m_life <= 0.0f)
	{
		alive = false;
		game.SpawnExplosion(pos.x, pos.y, 0.9f);
	}
}

void Comet::Draw(Game& game)
{
	float scale = 1.1f + 0.1f * sinf(age * 8.0f);
	DWORD color = 0xFFFFFFFF;
	if(m_life < 2.0f && (int(m_life * 8.0f) % 2) == 0)
		color = 0xFFFF8080;

	game.Draw(game.animComet, game.animComet.FrameAt(age), pos.x, pos.y, scale, 0.0f, color);
}

Explosion::Explosion(float x, float y, float scale)
	: GameObject(x, y, 0.0f)
	, m_scale(scale)
{
}

void Explosion::Update(float dt, Game& game)
{
	age += dt;
	if(age >= game.animExplosion.frames / game.animExplosion.fps)
		alive = false;
}

void Explosion::Draw(Game& game)
{
	int f = int(age * game.animExplosion.fps);
	if(f >= game.animExplosion.frames)
		f = game.animExplosion.frames - 1;
	game.Draw(game.animExplosion, f, pos.x, pos.y, m_scale * 1.4f);
}
