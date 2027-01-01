// Game.h : حلقة اللعبة: الكاميرا + المدخلات + المشهد + ركوب المركبات
#pragma once
#include "Common.h"
#include "Input.h"
#include "Camera.h"
#include "Scene.h"

class Game
{
public:
	Game() : driving(NULL), backX(0), backZ(0), backHeading(0), wireframe(false), fog(true), showColliders(false), help(true) {}
	void Init();
	void Resize(int w, int h);
	void Update(float dt, const Input& in);
	void Render();
	void Shutdown();
	void GetStatus(char* buf, int fps) const;

	Camera camera;
	Scene  scene;
	Hud    hud;                  // نصوص التفاعل واسم المنطقة
private:
	DrivableUnit* driving;                       // المركبة التي يقودها اللاعب الآن (أو NULL)
	float backX, backZ, backHeading;             // مكان اللاعب قبل الركوب
	void Board(DrivableUnit* v);
	void GetOut();
	void UpdateDriving(float dt, const Input& in);
	void FollowPlayer();                         // يضع هدف الكاميرا عند عيني اللاعب
	void DrawHud();
	void DrawHelp() const;
	bool wireframe, fog, showColliders, help;
};
