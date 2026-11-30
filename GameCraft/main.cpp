#include "Config.h"
#include <glc2d.h>

#if defined(_DEBUG)
	#if defined(_M_X64)
		#pragma comment(lib, "glc2d_x64_debug.lib")
	#elif defined(_M_IX86)
		#pragma comment(lib, "glc2d_win32_debug.lib")
	#endif
#else
	#if defined(_M_X64)
		#pragma comment(lib, "glc2d_x64_release.lib")
	#elif defined(_M_IX86)
		#pragma comment(lib, "glc2d_win32_release.lib")
	#endif
#endif

#include "Game.h"

static int FrameMove() { return Game::Instance().Update(); }
static int Render()    { return Game::Instance().Render(); }

int main()
{
	g2_InitSdk();

	g2_SetClearColor(0xFF000000);
	g2_SetStateShow(0);
	g2_SetFrameMove(FrameMove);
	g2_SetRender(Render);

	if(FAILED(g2_CreateWin(100, 100, cfg::SCREEN_W, cfg::SCREEN_H, "Meteor Run")))
		return 0;

	Game::Instance().Init();

	g2_Run();

	Game::Instance().Destroy();
	g2_DestroyWin();
	return 0;
}
