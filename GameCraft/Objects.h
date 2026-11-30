#pragma once
#include "Config.h"
#include "glc2d.h"

class Game;

struct Anim
{
	int   tex    = -1;
	int   fw     = 0;
	int   fh     = 0;
	int   frames = 1;
	float fps    = 10.0f;

	void Load(const char* file, int frameW, int frameH, int frameCount, float framePerSec)
	{
		tex    = g2_TextureLoad(file);
		fw     = frameW;
		fh     = frameH;
		frames = frameCount;
		fps    = framePerSec;
	}

	void Release()
	{
		if(tex >= 0)
			g2_TextureRelease(tex);
		tex = -1;
	}

	int FrameAt(float t) const
	{
		if(frames <= 1)
			return 0;
		return int(t * fps) % frames;
	}
};

enum class ObjType { Meteor, Coin, Comet, Explosion };

class GameObject
{
public:
	GameObject(float x, float y, float r) : pos(x, y), vel(0.0f, 0.0f), radius(r) {}
	virtual ~GameObject() {}

	virtual void    Update(float dt, Game& game) = 0;
	virtual void    Draw(Game& game) = 0;
	virtual ObjType Type() const = 0;

	VEC2  pos;
	VEC2  vel;
	float radius;
	float age   = 0.0f;
	bool  alive = true;
};

class Player
{
public:
	void Reset();
	void Update(float dt, const KEYCODE* key);
	void Draw(Game& game);
	bool Hit();

	VEC2  pos;
	float radius   = 18.0f;
	int   hp       = cfg::PLAYER_HP;
	float invTimer = 0.0f;
	float age      = 0.0f;
};

class Meteor : public GameObject
{
public:
	Meteor(float x, float y, float vx, float vy, int variant, float scale);
	void    Update(float dt, Game& game) override;
	void    Draw(Game& game) override;
	ObjType Type() const override { return ObjType::Meteor; }

private:
	int   m_variant;
	float m_scale;
	float m_angle = 0.0f;
	float m_spin;
};

class Coin : public GameObject
{
public:
	Coin(float x, float y);
	void    Update(float dt, Game& game) override;
	void    Draw(Game& game) override;
	ObjType Type() const override { return ObjType::Coin; }

private:
	float m_baseX;
};

class Comet : public GameObject
{
public:
	Comet(float x, float y);
	void    Update(float dt, Game& game) override;
	void    Draw(Game& game) override;
	ObjType Type() const override { return ObjType::Comet; }

private:
	float m_speed;
	float m_life;
};

class Explosion : public GameObject
{
public:
	Explosion(float x, float y, float scale);
	void    Update(float dt, Game& game) override;
	void    Draw(Game& game) override;
	ObjType Type() const override { return ObjType::Explosion; }

private:
	float m_scale;
};
