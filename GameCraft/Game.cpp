#include "Game.h"
#include <algorithm>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

Game& Game::Instance()
{
	static Game instance;
	return instance;
}

bool Game::Init()
{
	g2_SetClearColor(0xFF000000);

	animPlayer.Load   ("Texture/player.png",    64, 64, 4, 12.0f);
	animMeteor.Load   ("Texture/meteor.png",    64, 64, 3,  1.0f);
	animCoin.Load     ("Texture/coin.png",      32, 32, 6, 10.0f);
	animExplosion.Load("Texture/explosion.png", 64, 64, 8, 16.0f);
	animComet.Load    ("Texture/comet.png",     48, 48, 2,  6.0f);

	m_texSky[0]    = g2_TextureLoad("Texture/sky1.png");
	m_texSky[1]    = g2_TextureLoad("Texture/sky2.png");
	m_texSky[2]    = g2_TextureLoad("Texture/sky3.png");
	m_texStarFar   = g2_TextureLoad("Texture/bg_far.png");
	m_texStarNear  = g2_TextureLoad("Texture/bg_near.png");
	m_texHeart     = g2_TextureLoad("Texture/heart.png");
	m_texWarn      = g2_TextureLoad("Texture/warning.png");
	m_texProgBg    = g2_TextureLoad("Texture/ui/progress_bg.png");
	m_texProgFill  = g2_TextureLoad("Texture/ui/progress_fill.png");

	m_uiTitle.Load     ("Texture/ui/title.png",       600, 110, 1, 1.0f);
	m_uiSubtitle.Load  ("Texture/ui/subtitle.png",    720,  34, 1, 1.0f);
	m_uiPress.Load     ("Texture/ui/press_enter.png", 460,  48, 1, 1.0f);
	m_uiControls.Load  ("Texture/ui/controls.png",    720,  32, 1, 1.0f);
	m_uiStage[0].Load  ("Texture/ui/stage1.png",      640, 130, 1, 1.0f);
	m_uiStage[1].Load  ("Texture/ui/stage2.png",      640, 130, 1, 1.0f);
	m_uiStage[2].Load  ("Texture/ui/stage3.png",      640, 130, 1, 1.0f);
	m_uiHudTop.Load    ("Texture/ui/hud_top.png",     800,  44, 1, 1.0f);
	m_uiLbl[0].Load    ("Texture/ui/lbl_stage.png",    84,  24, 1, 1.0f);
	m_uiLbl[1].Load    ("Texture/ui/lbl_time.png",     84,  24, 1, 1.0f);
	m_uiLbl[2].Load    ("Texture/ui/lbl_coin.png",     84,  24, 1, 1.0f);
	m_uiLbl[3].Load    ("Texture/ui/lbl_score.png",    84,  24, 1, 1.0f);
	m_uiDigits.Load    ("Texture/ui/digits.png",       16,  24, 10, 1.0f);
	m_uiPause.Load     ("Texture/ui/pause.png",       800, 600, 1, 1.0f);
	m_uiPanelClear.Load("Texture/ui/panel_clear.png", 500, 340, 1, 1.0f);
	m_uiPanelOver.Load ("Texture/ui/panel_over.png",  500, 340, 1, 1.0f);
	m_uiPlayAgain.Load ("Texture/ui/play_again.png",  420,  36, 1, 1.0f);

	m_sndBgm    = g2_SoundLoad("sound/bgm.wav");
	m_sndCoin   = g2_SoundLoad("sound/coin.wav");
	m_sndHit    = g2_SoundLoad("sound/hit.wav");
	m_sndStage  = g2_SoundLoad("sound/stage.wav");
	m_sndClear  = g2_SoundLoad("sound/clear.wav");
	m_sndOver   = g2_SoundLoad("sound/gameover.wav");
	m_sndSelect = g2_SoundLoad("sound/select.wav");

	m_player.Reset();
	m_lastTime = g2_TimeGetTime();
	g2_SoundPlay(m_sndBgm, true);
	return true;
}

void Game::Destroy()
{
	m_objects.clear();

	g2_SoundStop(m_sndBgm);
	g2_SoundRelease(m_sndBgm);
	g2_SoundRelease(m_sndCoin);
	g2_SoundRelease(m_sndHit);
	g2_SoundRelease(m_sndStage);
	g2_SoundRelease(m_sndClear);
	g2_SoundRelease(m_sndOver);
	g2_SoundRelease(m_sndSelect);

	animPlayer.Release();
	animMeteor.Release();
	animCoin.Release();
	animExplosion.Release();
	animComet.Release();

	for(int i = 0; i < 3; ++i)
		g2_TextureRelease(m_texSky[i]);
	g2_TextureRelease(m_texStarFar);
	g2_TextureRelease(m_texStarNear);
	g2_TextureRelease(m_texHeart);
	g2_TextureRelease(m_texWarn);
	g2_TextureRelease(m_texProgBg);
	g2_TextureRelease(m_texProgFill);

	m_uiTitle.Release(); m_uiSubtitle.Release(); m_uiPress.Release(); m_uiControls.Release();
	for(int i = 0; i < 3; ++i) m_uiStage[i].Release();
	m_uiHudTop.Release();
	for(int i = 0; i < 4; ++i) m_uiLbl[i].Release();
	m_uiDigits.Release(); m_uiPause.Release();
	m_uiPanelClear.Release(); m_uiPanelOver.Release(); m_uiPlayAgain.Release();
}

float Game::Rand(float a, float b)
{
	std::uniform_real_distribution<float> dist(a, b);
	return dist(m_rng);
}

void Game::PlaySfx(int id)
{
	g2_SoundReset(id);
	g2_SoundPlay(id);
}

void Game::SpawnExplosion(float x, float y, float scale)
{
	m_objects.push_back(std::unique_ptr<GameObject>(new Explosion(x, y, scale)));
}

void Game::Draw(const Anim& a, int frame, float cx, float cy,
                float scale, float angle, DWORD color, bool shake)
{
	float sx = shake ? m_shakeX : 0.0f;
	float sy = shake ? m_shakeY : 0.0f;

	RECT rc;
	rc.left   = frame * a.fw;
	rc.top    = 0;
	rc.right  = (frame + 1) * a.fw;
	rc.bottom = a.fh;

	VEC2 trans(cx - a.fw * scale * 0.5f + sx, cy - a.fh * scale * 0.5f + sy);
	VEC2 scl(scale, scale);
	VEC2 center(cx + sx, cy + sy);

	g2_Draw2D(a.tex, &rc, &trans, &scl, &center, angle, color);
}

int Game::CurrentStage() const
{
	if(m_playTime >= cfg::STAGE3_TIME) return 3;
	if(m_playTime >= cfg::STAGE2_TIME) return 2;
	return 1;
}

int Game::Update()
{
	long long now = g2_TimeGetTime();
	float dt = float(now - m_lastTime) / 1000.0f;
	m_lastTime = now;
	if(dt < 0.0f)  dt = 0.0f;
	if(dt > 0.05f) dt = 0.05f;
	m_clock += dt;

	const KEYCODE* key = g2_GetKeyboard();
	if(Input::Pressed(key, VK_ESCAPE))
		PostMessage(g2_GetHwnd(), WM_CLOSE, 0, 0);

	float mul = (m_scene == Scene::Play) ? 1.0f + 0.4f * float(m_stage - 1) : 1.0f;
	m_scrollFar  += 25.0f * mul * dt;
	m_scrollNear += 80.0f * mul * dt;
	if(m_scrollFar  >= cfg::SCREEN_H) m_scrollFar  -= cfg::SCREEN_H;
	if(m_scrollNear >= cfg::SCREEN_H) m_scrollNear -= cfg::SCREEN_H;

	switch(m_scene)
	{
	case Scene::Title: UpdateTitle(key, dt); break;
	case Scene::Play:  UpdatePlay(key, dt);  break;
	default:           UpdateEnd(key, dt);   break;
	}
	return 0;
}

int Game::Render()
{
	switch(m_scene)
	{
	case Scene::Title: DrawTitle(); break;
	case Scene::Play:  DrawPlay();  break;
	default:           DrawEnd();   break;
	}
	return 0;
}

void Game::UpdateTitle(const KEYCODE* key, float dt)
{

	m_tMeteor -= dt;
	if(m_tMeteor <= 0.0f)
	{
		m_tMeteor = 0.9f;
		m_objects.push_back(std::unique_ptr<GameObject>(
			new Meteor(Rand(30.0f, 770.0f), -60.0f, Rand(-30.0f, 30.0f), Rand(90.0f, 150.0f),
			           int(Rand(0.0f, 3.0f)) % 3, Rand(0.7f, 1.3f))));
	}
	UpdateObjects(dt);

	if(Input::Pressed(key, VK_RETURN) || Input::Pressed(key, VK_SPACE))
	{
		PlaySfx(m_sndSelect);
		StartPlay();
	}
}

void Game::DrawTitle()
{
	DrawBackground();
	for(size_t i = 0; i < m_objects.size(); ++i)
		m_objects[i]->Draw(*this);

	float bob = sinf(m_clock * 2.0f) * 10.0f;
	Draw(animPlayer, animPlayer.FrameAt(m_clock), cfg::SCREEN_W * 0.5f, 390.0f + bob, 1.6f);

	DrawUi(m_uiTitle,    400.0f, 140.0f);
	DrawUi(m_uiSubtitle, 400.0f, 215.0f);
	if((int)(m_clock * 2.0f) % 2 == 0)
		DrawUi(m_uiPress, 400.0f, 490.0f);
	DrawUi(m_uiControls, 400.0f, 545.0f);
}

void Game::StartPlay()
{
	m_objects.clear();
	m_warns.clear();
	m_player.Reset();

	m_playTime  = 0.0f;
	m_stage     = 1;
	m_prevStage = 1;
	m_skyFade   = 0.0f;
	m_banner    = 2.5f;
	m_paused    = false;
	m_coins     = 0;
	m_coinScore = 0;
	m_shakeTime = 0.0f;
	m_shakeX    = 0.0f;
	m_shakeY    = 0.0f;

	m_tMeteor = 0.5f;
	m_tSide   = 2.0f;
	m_tCoin   = 1.5f;
	m_tComet  = 3.0f;
	m_tShower = 8.0f;

	m_scene = Scene::Play;

	g2_SoundReset(m_sndBgm);
	g2_SoundPlay(m_sndBgm, true);
}

void Game::EndPlay(bool cleared)
{
	m_finalScore = m_coinScore + int(m_playTime * 10.0f);
	if(m_finalScore > m_bestScore)
		m_bestScore = m_finalScore;

	m_scene    = cleared ? Scene::Clear : Scene::Over;
	m_endTimer = 0.0f;
	m_shakeTime = 0.0f;
	m_shakeX = m_shakeY = 0.0f;

	g2_SoundStop(m_sndBgm);
	PlaySfx(cleared ? m_sndClear : m_sndOver);

	if(!cleared)
		SpawnExplosion(m_player.pos.x, m_player.pos.y, 2.0f);
}

void Game::UpdatePlay(const KEYCODE* key, float dt)
{
	if(Input::Pressed(key, 'P'))
		m_paused = !m_paused;
	if(m_paused)
		return;

	m_playTime += dt;

	int s = CurrentStage();
	if(s != m_stage)
	{
		m_prevStage = m_stage;
		m_stage     = s;
		m_skyFade   = 1.0f;
		m_banner    = 2.5f;
		PlaySfx(m_sndStage);
	}
	if(m_skyFade > 0.0f) m_skyFade -= dt * 0.7f;
	if(m_banner  > 0.0f) m_banner  -= dt;

	m_player.Update(dt, key);
	SpawnLogic(dt);
	UpdateObjects(dt);
	CheckCollision();

	if(m_shakeTime > 0.0f)
	{
		m_shakeTime -= dt;
		float k = Clamp01(m_shakeTime / 0.35f);
		m_shakeX = Rand(-8.0f, 8.0f) * k;
		m_shakeY = Rand(-8.0f, 8.0f) * k;
	}
	else
	{
		m_shakeX = m_shakeY = 0.0f;
	}

	if(m_player.hp <= 0)                       EndPlay(false);
	else if(m_playTime >= cfg::CLEAR_TIME)     EndPlay(true);
}

void Game::SpawnLogic(float dt)
{
	const float ramp = m_playTime;
	const float W    = float(cfg::SCREEN_W);

	m_tMeteor -= dt;
	if(m_tMeteor <= 0.0f)
	{
		static const float interval[3] = { 0.85f, 0.60f, 0.46f };
		m_tMeteor = interval[m_stage - 1] * Rand(0.8f, 1.2f);
		m_objects.push_back(std::unique_ptr<GameObject>(
			new Meteor(Rand(30.0f, W - 30.0f), -60.0f, Rand(-35.0f, 35.0f),
			           Rand(170.0f, 240.0f) + ramp * 2.0f,
			           int(Rand(0.0f, 3.0f)) % 3, Rand(0.7f, 1.3f))));
	}

	if(m_stage >= 2)
	{
		m_tSide -= dt;
		if(m_tSide <= 0.0f)
		{
			m_tSide = (m_stage == 2 ? 1.7f : 1.1f) * Rand(0.8f, 1.2f);
			bool  fromLeft = Rand(0.0f, 1.0f) < 0.5f;
			float vx = Rand(150.0f, 230.0f) + ramp;
			m_objects.push_back(std::unique_ptr<GameObject>(
				new Meteor(fromLeft ? -60.0f : W + 60.0f, Rand(40.0f, 380.0f),
				           fromLeft ? vx : -vx, Rand(40.0f, 130.0f),
				           int(Rand(0.0f, 3.0f)) % 3, Rand(0.8f, 1.2f))));
		}
	}

	m_tCoin -= dt;
	if(m_tCoin <= 0.0f)
	{
		m_tCoin = 2.4f * Rand(0.8f, 1.3f);
		m_objects.push_back(std::unique_ptr<GameObject>(new Coin(Rand(50.0f, W - 50.0f), -30.0f)));
	}

	if(m_stage >= 3)
	{
		m_tComet -= dt;
		if(m_tComet <= 0.0f)
		{
			m_tComet = 4.5f;
			int count = 0;
			for(size_t i = 0; i < m_objects.size(); ++i)
				if(m_objects[i]->alive && m_objects[i]->Type() == ObjType::Comet)
					++count;
			if(count < 3)
				m_objects.push_back(std::unique_ptr<GameObject>(new Comet(Rand(60.0f, W - 60.0f), -40.0f)));
		}

		m_tShower -= dt;
		if(m_tShower <= 0.0f)
		{
			m_tShower = 11.0f;
			const int lanes = 8;
			int gap = int(Rand(0.0f, float(lanes))) % lanes;
			for(int l = 0; l < lanes; ++l)
			{
				if(l == gap) continue;
				Warn w;
				w.x = (l + 0.5f) * (W / lanes);
				w.t = 1.3f;
				m_warns.push_back(w);
			}
		}
	}

	for(size_t i = 0; i < m_warns.size(); ++i)
	{
		m_warns[i].t -= dt;
		if(m_warns[i].t <= 0.0f)
			m_objects.push_back(std::unique_ptr<GameObject>(
				new Meteor(m_warns[i].x, -50.0f, 0.0f, 340.0f + ramp, int(Rand(0.0f, 3.0f)) % 3, 1.0f)));
	}
	m_warns.erase(std::remove_if(m_warns.begin(), m_warns.end(),
	              [](const Warn& w) { return w.t <= 0.0f; }), m_warns.end());
}

void Game::UpdateObjects(float dt)
{

	for(size_t i = 0, n = m_objects.size(); i < n; ++i)
		m_objects[i]->Update(dt, *this);

	m_objects.erase(std::remove_if(m_objects.begin(), m_objects.end(),
	                [](const std::unique_ptr<GameObject>& o) { return !o->alive; }), m_objects.end());
}

void Game::CheckCollision()
{
	for(size_t i = 0, n = m_objects.size(); i < n; ++i)
	{
		GameObject* o = m_objects[i].get();
		if(!o->alive || o->Type() == ObjType::Explosion)
			continue;

		float dx = o->pos.x - m_player.pos.x;
		float dy = o->pos.y - m_player.pos.y;
		float rr = o->radius + m_player.radius;
		if(dx * dx + dy * dy > rr * rr)
			continue;

		if(o->Type() == ObjType::Coin)
		{
			o->alive = false;
			++m_coins;
			m_coinScore += 100 * m_stage;
			PlaySfx(m_sndCoin);
		}
		else if(m_player.Hit())
		{
			o->alive = false;
			SpawnExplosion(o->pos.x, o->pos.y, 0.9f);
			SpawnExplosion(m_player.pos.x, m_player.pos.y, 1.0f);
			PlaySfx(m_sndHit);
			m_shakeTime = 0.35f;
		}
	}
}

void Game::DrawPlay()
{
	DrawBackground();

	for(size_t i = 0; i < m_warns.size(); ++i)
	{
		RECT rc = { 0, 0, 32, 32 };
		VEC2 t(m_warns[i].x - 21.0f, 56.0f);
		VEC2 s(1.3f, 1.3f);
		DWORD c = ((int)(m_warns[i].t * 10.0f) % 2) ? 0xFFFFFFFF : 0x66FFFFFF;
		g2_Draw2D(m_texWarn, &rc, &t, &s, NULL, 0.0f, c);
	}

	for(size_t i = 0; i < m_objects.size(); ++i)
		m_objects[i]->Draw(*this);
	if(m_player.hp > 0)
		m_player.Draw(*this);

	DrawHud();

	if(m_banner > 0.0f)
	{
		DWORD a = (DWORD)(255.0f * Clamp01(m_banner)) << 24;
		DrawUi(m_uiStage[m_stage - 1], 400.0f, 260.0f, a | 0x00FFFFFF);
	}

	if(m_paused)
		DrawUi(m_uiPause, 400.0f, 300.0f);
}

void Game::DrawHud()
{
	DrawUi(m_uiHudTop, 400.0f, 22.0f);

	for(int i = 0; i < cfg::PLAYER_HP; ++i)
	{
		RECT rc = { 0, 0, 28, 28 };
		VEC2 t(12.0f + i * 34.0f, 8.0f);
		g2_Draw2D(m_texHeart, &rc, &t, NULL, NULL, 0.0f, i < m_player.hp ? 0xFFFFFFFF : 0x44FFFFFF);
	}

	int timeLeft = int(ceilf(cfg::CLEAR_TIME - m_playTime));
	if(timeLeft < 0) timeLeft = 0;
	int score = m_coinScore + int(m_playTime * 10.0f);

	DrawUi(m_uiLbl[0], 130.0f + 42.0f, 22.0f);  DrawNumber(m_stage,  218.0f, 22.0f);
	DrawUi(m_uiLbl[1], 260.0f + 42.0f, 22.0f);  DrawNumber(timeLeft, 348.0f, 22.0f);
	DrawUi(m_uiLbl[2], 410.0f + 42.0f, 22.0f);  DrawNumber(m_coins,  498.0f, 22.0f);
	DrawUi(m_uiLbl[3], 580.0f + 42.0f, 22.0f);  DrawNumber(score,    668.0f, 22.0f);

	VEC2 p(20.0f, 580.0f);
	RECT full = { 0, 0, 760, 8 };
	g2_Draw2D(m_texProgBg, &full, &p);
	int w = int(760.0f * Clamp01(m_playTime / cfg::CLEAR_TIME));
	if(w > 0)
	{
		RECT part = { 0, 0, w, 8 };
		g2_Draw2D(m_texProgFill, &part, &p);
	}
}

void Game::UpdateEnd(const KEYCODE* key, float dt)
{
	m_endTimer += dt;
	UpdateObjects(dt);

	if(m_scene == Scene::Clear)
	{
		m_tCoin -= dt;
		if(m_tCoin <= 0.0f)
		{
			m_tCoin = 0.25f;
			SpawnExplosion(Rand(100.0f, 700.0f), Rand(70.0f, 300.0f), Rand(0.8f, 1.6f));
		}
	}

	if(m_endTimer > 0.8f && (Input::Pressed(key, VK_RETURN) || Input::Pressed(key, VK_SPACE)))
	{
		PlaySfx(m_sndSelect);
		StartPlay();
	}
}

void Game::DrawEnd()
{
	DrawBackground();
	if(m_scene == Scene::Clear)
		m_player.Draw(*this);
	for(size_t i = 0; i < m_objects.size(); ++i)
		m_objects[i]->Draw(*this);

	DrawUi(m_scene == Scene::Clear ? m_uiPanelClear : m_uiPanelOver, 400.0f, 300.0f);
	DrawNumber(m_finalScore,      450.0f, 130.0f + 150.0f, 1.5f);
	DrawNumber(m_bestScore,       450.0f, 130.0f + 205.0f);
	DrawNumber(m_coins,           450.0f, 130.0f + 245.0f);
	DrawNumber(int(m_playTime),   450.0f, 130.0f + 285.0f);

	if(m_endTimer > 0.8f && (int)(m_clock * 2.0f) % 2 == 0)
		DrawUi(m_uiPlayAgain, 400.0f, 445.0f);
}

void Game::DrawBackground()
{
	RECT rc = { 0, 0, cfg::SCREEN_W, cfg::SCREEN_H };
	VEC2 p0(0.0f, 0.0f);

	int cur = m_stage - 1;
	if(m_skyFade > 0.0f)
	{

		g2_Draw2D(m_texSky[m_prevStage - 1], &rc, &p0);
		DWORD a = (DWORD)(255.0f * (1.0f - Clamp01(m_skyFade)));
		g2_Draw2D(m_texSky[cur], &rc, &p0, NULL, NULL, 0.0f, (a << 24) | 0x00FFFFFF);
	}
	else
	{
		g2_Draw2D(m_texSky[cur], &rc, &p0);
	}

	VEC2 a1(0.0f, m_scrollFar);
	VEC2 a2(0.0f, m_scrollFar - cfg::SCREEN_H);
	g2_Draw2D(m_texStarFar, &rc, &a1);
	g2_Draw2D(m_texStarFar, &rc, &a2);

	VEC2 b1(0.0f, m_scrollNear);
	VEC2 b2(0.0f, m_scrollNear - cfg::SCREEN_H);
	g2_Draw2D(m_texStarNear, &rc, &b1);
	g2_Draw2D(m_texStarNear, &rc, &b2);
}

void Game::DrawUi(const Anim& img, float cx, float cy, DWORD color)
{
	Draw(img, 0, cx, cy, 1.0f, 0.0f, color, false);
}

void Game::DrawNumber(int value, float left, float cy, float scale, DWORD color)
{
	if(value < 0)
		value = 0;

	char buf[16];
	snprintf(buf, sizeof(buf), "%d", value);

	const float advance = m_uiDigits.fw * scale;
	for(int i = 0; buf[i] != 0; ++i)
		Draw(m_uiDigits, buf[i] - '0', left + advance * (i + 0.5f), cy, scale, 0.0f, color, false);
}
