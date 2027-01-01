// main.cpp : نافذة Win32 + سياق OpenGL + حلقة التشغيل
#include "Common.h"
#include "Game.h"

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")
#pragma comment(lib, "winmm.lib")

HDC   hDC = NULL;
HGLRC hRC = NULL;
HWND  hWnd = NULL;

Input g_input;
Game  g_game;
static int g_lastX = 0, g_lastY = 0;

LRESULT CALLBACK WndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
	switch (msg)
	{
	case WM_SIZE:
		if (hRC) g_game.Resize(LOWORD(lp), HIWORD(lp));
		return 0;

	case WM_KEYDOWN:
		if (wp < 256)
		{
			if (!(lp & (1 << 30))) g_input.pressed[wp] = true;     // أول ضغطة فقط
			g_input.key[wp] = true;
		}
		if (wp == VK_ESCAPE) PostQuitMessage(0);
		return 0;
	case WM_KEYUP:
		if (wp < 256) g_input.key[wp] = false;
		return 0;
	case WM_KILLFOCUS:
		g_input.Clear();
		return 0;

	case WM_LBUTTONDOWN: g_input.lbtn = true;  SetCapture(h); return 0;
	case WM_LBUTTONUP:   g_input.lbtn = false; if (!g_input.rbtn) ReleaseCapture(); return 0;
	case WM_RBUTTONDOWN: g_input.rbtn = true;  SetCapture(h); return 0;
	case WM_RBUTTONUP:   g_input.rbtn = false; if (!g_input.lbtn) ReleaseCapture(); return 0;
	case WM_MOUSEMOVE:
	{
		int x = (short)LOWORD(lp), y = (short)HIWORD(lp);
		g_input.dx += x - g_lastX;
		g_input.dy += y - g_lastY;
		g_lastX = x; g_lastY = y;
		return 0;
	}
	case WM_MOUSEWHEEL:
		g_input.wheel += (short)HIWORD(wp) / 120;
		return 0;

	case WM_CLOSE:
		PostQuitMessage(0);
		return 0;
	}
	return DefWindowProc(h, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int)
{
	WNDCLASS wc = {0};
	wc.style         = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
	wc.lpfnWndProc   = WndProc;
	wc.hInstance     = hInst;
	wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
	wc.lpszClassName = "UnderwaterGL";
	RegisterClass(&wc);

	hWnd = CreateWindow("UnderwaterGL", "Underwater World", WS_OVERLAPPEDWINDOW | WS_VISIBLE,
	                    40, 30, 1200, 700, NULL, NULL, hInst, NULL);

	hDC = GetDC(hWnd);
	PIXELFORMATDESCRIPTOR pfd = {0};
	pfd.nSize        = sizeof(pfd);
	pfd.nVersion     = 1;
	pfd.dwFlags      = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	pfd.iPixelType   = PFD_TYPE_RGBA;
	pfd.cColorBits   = 32;
	pfd.cDepthBits   = 24;
	pfd.cStencilBits = 8;                   // للمرايا والانعكاس
	SetPixelFormat(hDC, ChoosePixelFormat(hDC, &pfd), &pfd);
	hRC = wglCreateContext(hDC);
	wglMakeCurrent(hDC, hRC);

	g_game.Init();
	RECT r; GetClientRect(hWnd, &r);
	g_game.Resize(r.right, r.bottom);

	DWORD last = GetTickCount(), fpsT = last;
	int frames = 0, fps = 0;
	bool running = true;
	while (running)
	{
		MSG msg;
		while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT) running = false;
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		if (!running) break;

		DWORD now = GetTickCount();
		float dt = (now - last) / 1000.0f;
		last = now;
		if (dt > 0.1f) dt = 0.1f;

		g_game.Update(dt, g_input);
		g_game.Render();
		SwapBuffers(hDC);
		g_input.EndFrame();

		frames++;
		if (now - fpsT >= 500)
		{
			fps = frames * 1000 / (now - fpsT); frames = 0; fpsT = now;
			char title[300];
			g_game.GetStatus(title, fps);
			SetWindowTextA(hWnd, title);
		}
		Sleep(1);
	}

	g_game.Shutdown();
	wglMakeCurrent(NULL, NULL);
	wglDeleteContext(hRC);
	ReleaseDC(hWnd, hDC);
	return 0;
}
