#pragma once
#include "Config.h"
#include "glc2d.h"
#include "Objects.h"
#include <vector>
#include <memory>
#include <random>

namespace Input
{

	inline bool Held(const KEYCODE* k, int vk)    { return k[vk] == EINPUT_DOWN || k[vk] == EINPUT_PRESS; }
	inline bool Pressed(const KEYCODE* k, int vk) { return k[vk] == EINPUT_DOWN; }
}

enum class Scene { Title, Play, Clear, Over };

struct Warn
{
	float x;
	float t;
};

class Game
{
public:
	static Game& Instance();

	bool Init();
	void Destroy();
	int  Update();
	int  Render();

	void   Draw(const Anim& a, int frame, float cx, float cy,
	            float scale = 1.0f, float angle = 0.0f, DWORD color = 0xFFFFFFFF, bool shake = true);
	void   SpawnExplosion(float x, float y, float scale = 1.0f);
	void   PlaySfx(int id);
	float  Rand(float a, float b);
	Player& GetPlayer() { return m_player; }

	Anim animPlayer, animMeteor, animCoin, animExplosion, animComet;

private:
	Game() {}

	void UpdateTitle(const KEYCODE* key, float dt);
	void UpdatePlay(const KEYCODE* key, float dt);
	void UpdateEnd(const KEYCODE* key, float dt);
	void DrawTitle();
	void DrawPlay();
	void DrawEnd();

	void StartPlay();
	void EndPlay(bool cleared);
	void SpawnLogic(float dt);
	void UpdateObjects(float dt);
	void CheckCollision();

	void DrawBackground();
	void DrawHud();
	void DrawUi(const Anim& img, float cx, float cy, DWORD color = 0xFFFFFFFF);
	void DrawNumber(int value, float left, float cy, float scale = 1.0f, DWORD color = 0xFFFFFFFF);

	int   CurrentStage() const;
	float Clamp01(float v) const { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }

private:
	Scene m_scene = Scene::Title;
	std::mt19937 m_rng{ 12345u };

	long long m_lastTime = 0;
	float m_clock        = 0.0f;
	float m_playTime     = 0.0f;

	Player m_player;
	std::vector<std::unique_ptr<GameObject>> m_objects;
	std::vector<Warn> m_warns;
	int   m_stage      = 1;
	int   m_prevStage  = 1;
	float m_skyFade    = 0.0f;
	float m_banner     = 0.0f;
	bool  m_paused     = false;
	int   m_coins      = 0;
	int   m_coinScore  = 0;
	int   m_bestScore  = 0;
	int   m_finalScore = 0;
	float m_shakeTime  = 0.0f;
	float m_shakeX     = 0.0f;
	float m_shakeY     = 0.0f;
	float m_endTimer   = 0.0f;

	float m_tMeteor = 0.0f;
	float m_tSide   = 0.0f;
	float m_tCoin   = 0.0f;
	float m_tComet  = 0.0f;
	float m_tShower = 0.0f;

	float m_scrollFar  = 0.0f;
	float m_scrollNear = 0.0f;

	int m_texSky[3]  = { -1, -1, -1 };
	int m_texStarFar = -1, m_texStarNear = -1, m_texHeart = -1, m_texWarn = -1;
	int m_texProgBg = -1, m_texProgFill = -1;

	Anim m_uiTitle, m_uiSubtitle, m_uiPress, m_uiControls;
	Anim m_uiStage[3];
	Anim m_uiHudTop, m_uiLbl[4];
	Anim m_uiDigits;
	Anim m_uiPause, m_uiPanelClear, m_uiPanelOver, m_uiPlayAgain;
	int m_sndBgm = -1, m_sndCoin = -1, m_sndHit = -1, m_sndStage = -1;
	int m_sndClear = -1, m_sndOver = -1, m_sndSelect = -1;
};
