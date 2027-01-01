#include "Common.h"
#include "Game.h"

void Game::Init()
{
	Gfx::SetupDefaultState();
	Sound::Init();
	scene.Init();
	hud.Init();
}

void Game::Shutdown()
{
	Sound::Shutdown();
	scene.Shutdown();
	TextureManager::Clear();
}

void Game::Resize(int w, int h)
{
	if (h == 0) h = 1;
	hud.Resize(w, h);
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(60.0, (double)w / h, 0.1, 500.0);
	glMatrixMode(GL_MODELVIEW);
}

// ---------------- المركبات ----------------
void Game::Board(DrivableUnit* v)
{
	driving = v;
	backX = scene.player.X(); backZ = scene.player.Z(); backHeading = scene.player.Heading();
	v->Board();
	scene.player.StartBoarding();
	if (camera.Mode() == CAM_FIRST) camera.SetMode(CAM_DRIVER);
}

void Game::GetOut()
{
	float px = backX, pz = backZ, h = backHeading;
	driving->Leave(px, pz, h);                   // المائية: تعود إلى مرساها ويبقى مكان اللاعب كما كان. السيارة: مكان بجانبها
	driving = NULL;
	scene.player.Teleport(px, pz, h);
	if (camera.Mode() == CAM_DRIVER) camera.SetMode(CAM_FIRST);
}

void Game::UpdateDriving(float dt, const Input& in)
{
	bool busy = scene.player.Boarding();         // أثناء حركة الركوب لا قيادة
	if (!busy) driving->Drive(dt, in);
	float sx, sy, sz;
	driving->Seat(sx, sy, sz);
	bool hands = in.key['W'] || in.key['S'] || in.key['A'] || in.key['D'] || fabsf(driving->Speed()) > 0.4f;
	scene.player.Ride(dt, sx, sy, sz, driving->Heading(), driving->Turn(), hands);
}

void Game::FollowPlayer()
{
	const Player& p = scene.player;
	float h = p.Heading() * DEG2RAD, up = p.InVehicle() ? 0.74f : 1.65f, fwd = p.InVehicle() ? 0.10f : 0.12f;      // من المقعد أو من القدمين
	bool eyes = (camera.Mode() == CAM_DRIVER || camera.Mode() == CAM_FIRST);
	if (!eyes) fwd = 0;
	camera.SetFollow(p.X() + sinf(h) * fwd, p.Y() + up, p.Z() - cosf(h) * fwd, p.Heading(), driving ? 8.5f : 5.5f);
	camera.SetOrbitTarget(p.X(), p.Y() + 1.1f, p.Z());
}

void Game::Update(float dt, const Input& in)
{
	// مفاتيح عامة
	if (in.pressed[KEY_TAB]) camera.NextMode(driving != NULL);
	if (in.pressed[KEY_F1]) help = !help;
	if (in.pressed[KEY_F2]) wireframe = !wireframe;
	if (in.pressed[KEY_F3]) { fog = !fog; Gfx::EnableFog(fog); }
	if (in.pressed[KEY_F4]) showColliders = !showColliders;
	if (in.pressed['M']) Sound::ToggleMute();                // كتم/تشغيل الصوت
	for (int i = 0; i < 9; i++)                       // 1..9 : انتقال سريع إلى الأماكن التي سجّلتها الأقسام (Scene::AddPlace)
		if (in.pressed['1' + i] && !(driving && scene.player.Boarding()))
		{
			float px, pz, h;
			if (!scene.TeleportSpot(i, px, pz, h)) continue;     // لم يسجّل أي قسم هذا المفتاح
			if (driving) driving->Park(px, pz, h);                // السيارة تنتقل مع سائقها ، والمركبات المائية تتجاهل الطلب
			else scene.player.Teleport(px, pz, h);
		}

	// العالم: الشخصية تتحرك في FIRST و THIRD ، وزر F يتفاعل قربها (أو قرب الكاميرا في الأنماط الأخرى)
	bool wasDriving = (driving != NULL);
	if (driving)
	{
		if (in.pressed['F'] && !scene.player.Boarding()) GetOut();
		else UpdateDriving(dt, in);
	}
	bool walking = !wasDriving && (camera.Mode() == CAM_THIRD || camera.Mode() == CAM_FIRST);
	float ix, iy, iz;
	camera.GetPosition(ix, iy, iz);
	if (walking || wasDriving) { ix = scene.player.X(); iz = scene.player.Z(); }
	scene.Update(dt, in, walking, !wasDriving, ix, iz);
	DrivableUnit* asked = scene.TakeVehicleRequest();
	if (asked && walking) Board(asked);

	FollowPlayer();
	camera.Update(dt, in, scene.world);

	float x, y, z;
	camera.GetPosition(x, y, z);
	scene.zones.Update(x, y, z);
	Sound::Update(dt);
}

void Game::Render()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
	glLoadIdentity();
	camera.Apply();

	float cx, cy, cz;
	camera.GetPosition(cx, cy, cz);
	scene.ApplyLights(cx, cz);

	Scene::PlayerView body = Scene::BODY_FULL;               // من عيني اللاعب: لا نرسم رأسه (في المركبة تظهر يداه على المقود)
	if (camera.Mode() == CAM_DRIVER) body = Scene::BODY_NO_HEAD;
	if (camera.Mode() == CAM_FIRST) body = Scene::BODY_HIDDEN;

	glPolygonMode(GL_FRONT_AND_BACK, wireframe ? GL_LINE : GL_FILL);
	scene.Render(cx, cy, cz, body, !wireframe);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	if (showColliders) scene.world.DrawDebug();
	DrawHud();
}

// الواجهة: نص F فوق رأس الشخصية (أو أسفل الشاشة) ، ونصوص Z و X و C داخل البيوت ، واسم المنطقة
void Game::DrawHud()
{
	float sx = hud.Width() * 0.5f, sy = hud.Height() * 0.22f;
	const char* text = driving ? (scene.player.Boarding() ? NULL : "get out") : scene.PromptText();
	if (driving) { sx = hud.Width() - 130.0f; sy = 24.0f; }      // في الزاوية حتى لا يغطي المقود
	else if (text && camera.Mode() == CAM_THIRD)
	{
		float px, py;
		if (hud.Project(scene.player.X(), scene.player.Y() + 2.2f, scene.player.Z(), px, py)) { sx = px; sy = py + 12.0f; }
	}
	hud.Begin();
	if (text) hud.Prompt(sx, sy, 'F', text);
	static const char keys[3] = {'C', 'X', 'Z'};
	for (int k = 0; k < 3; k++)                              // من الأسفل إلى الأعلى: C ثم X ثم Z
		if (!driving && scene.KeyText(keys[k])) hud.Prompt(hud.Width() * 0.5f, hud.Height() * 0.04f + 46.0f * k, keys[k], scene.KeyText(keys[k]));
	if (help) DrawHelp();
	if (scene.ZoneTimer() > 0.0f && scene.ZoneName()) hud.Banner(scene.ZoneName(), scene.ZoneTimer());
	hud.End();
}

void Game::DrawHelp() const                                  // F1: لوحة المفاتيح حسب الوضع الحالي
{
	static const char* walk[] = {"W/S  walk    A/D  turn", "Shift  run    Space  jump", "F  doors, rides, vehicles", "Z X C  lamp, curtain, radio", "Tab  camera    1-9  places", "M  mute    F1  hide help"};
	static const char* drive[] = {"W  forward    S  reverse", "A/D  steer", "F  get out", "Tab  driver's seat / third", "M  mute    F1  hide help"};
	const char** line = driving ? drive : walk;
	int n = driving ? 5 : 6;
	const float size = 17.0f, step = 23.0f;
	float top = hud.Height() - 14.0f;
	hud.Rect(10, top - step * n - 10, 320, top + 2, 0.04f, 0.08f, 0.14f, 0.50f);
	for (int i = 0; i < n; i++) hud.Text(20, top - step * (i + 1), size, line[i], 0.95f, 0.97f, 1.0f, 0.95f);
}

void Game::GetStatus(char* buf, int fps) const
{
	float x, y, z;
	camera.GetPosition(x, y, z);
	sprintf(buf, "Underwater World | %s | (%.0f, %.0f, %.0f) | %d FPS | Tab=Camera  F1=Help  M=Mute%s  F2=Wire F3=Fog F4=Colliders",
	        camera.ModeName(), x, y, z, fps, Sound::Muted() ? "(ON)" : "");
}
