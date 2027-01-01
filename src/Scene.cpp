#include "Common.h"
#include "Scene.h"
#include "Sections/Sections.h"

// ---------------- التسجيل: ما تضيفه الأقسام ----------------
void Scene::AddVehicle(DrivableUnit* v, float x, float y, float z, float yaw)
{
	units.Add(v, x, y, z, yaw, 0);
	vehicles.push_back(v);
}
void Scene::AddMirror(float x, float y, float z, float yaw, float w, float h, float unitX, float unitZ)
{
	MirrorPlace m = {new Mirror(), unitX, unitZ};
	m.mirror->Init(x, y, z, yaw, w, h);
	mirrors.push_back(m);
}
void Scene::AddPlace(int key, float x, float z, float heading)
{
	Place p = {x, z, heading, true};
	if (key >= 1 && key <= 9) places[key - 1] = p;
}
bool Scene::TeleportSpot(int i, float& px, float& pz, float& heading) const
{
	if (i < 0 || i > 8 || !places[i].on) return false;
	px = places[i].x; pz = places[i].z; heading = places[i].heading;
	return true;
}

void Scene::Init()
{
	PreloadTextures();                   // الخامات المشتركة قبل أي Display List

	// ---- الماء: لون الخلفية + ضباب ----
	Gfx::SetUnderwaterFog(0.04f, 0.30f, 0.50f, 0.018f);

	// ---- ضوء الشمس ----
	lights[0].enabled = true;
	lights[0].SetDirectional(-0.3f, -1.0f, -0.4f);
	lights[0].SetColor(0.8f, 0.9f, 1.0f);
	lights[0].ambient[0] = 0.1f; lights[0].ambient[1] = 0.15f; lights[0].ambient[2] = 0.2f;

	sky.Init();

	// ---- التضاريس: لا ديكور حول المباني ومكان البداية ----
	terrain.Exclude(0, 2, 6);
	AddResident(new SeahorseResident(4.2f, 7.8f, 0, 0.95f, 0.60f, 0.25f));      // ساكن قرب نقطة البداية
	RegisterSections(*this);             // كل قسم يضيف مبانيه وسكانه ومركباته
	units.ClearTerrain(terrain);
	terrain.ExcludeRect(-66, 34, -14, 78);  // البحيرة
	for (int i = 0; i < 3; i++) { const RoadRect& r = Roads::R(i); terrain.ExcludeRect(r.x0 - 1.5f, r.z0 - 1.5f, r.x1 + 1.5f, r.z1 + 1.5f); }   // لا ديكور على الطرق
	world.SetGround(&terrain);           // الكاميرا والكرات لا تدخل الأرض
	terrain.Init(world);
	roads.Init(world);

	lake.Init(world);
	units.Init(world);                   // المباني والمركبات وتصادمها
	for (size_t i = 0; i < residents.size(); i++) residents[i]->Init(world, GroundAt(residents[i]->X(), residents[i]->Z()));

	player.Init();
	player.Teleport(0, 1.5f, 0);         // نقطة البداية: على الطريق ننظر نحو البيوت

	chWater = Sound::StartLoop("amb_water.wav", 0.45f);       // أجواء الماء العامة (دائمة)
	chTrench = Sound::StartLoop("amb_trench.wav", 0.0f);      // أجواء الخندق (تقوى مع العمق)
}

void Scene::Shutdown()
{
	units.Clear();
	vehicles.clear();
	for (size_t i = 0; i < residents.size(); i++) delete residents[i];
	residents.clear();
	player.Shutdown();
	lake.Shutdown();
	for (size_t i = 0; i < mirrors.size(); i++) delete mirrors[i].mirror;
	mirrors.clear();
	terrain.Shutdown();
	roads.Shutdown();
	sky.Shutdown();
}

DrivableUnit* Scene::TakeVehicleRequest()
{
	for (size_t i = 0; i < vehicles.size(); i++) if (vehicles[i]->TakeRequest()) return vehicles[i];
	return NULL;
}

float Scene::GroundAt(float x, float z) const
{
	return MaxF(terrain.HeightAt(x, z), units.FloorAt(x, z));
}

void Scene::Update(float dt, const Input& in, bool controlPlayer, bool interact, float ix, float iz)
{
	sky.Update(dt); terrain.Update(dt); water.Update(dt); bubbles.Update(dt); fish.Update(dt); lake.Update(dt);
	if (controlPlayer) player.Update(dt, in, world, *this);
	else if (!player.InVehicle()) player.Animate(dt);                  // كاميرا حرة: يقف ويتنفس
	for (size_t i = 0; i < residents.size(); i++) residents[i]->Update(dt, player.X(), player.Z());

	// التفاعل: F للأبواب والألعاب والمركبات ، و Z و X و C لقطع البيوت
	static const char keys[3] = {'Z', 'X', 'C'};
	if (interact && in.pressed['F']) units.Interact(ix, iz);
	for (int k = 0; k < 3; k++) if (interact && in.pressed[(int)keys[k]]) units.PressKey(keys[k], ix, iz);
	units.Update(dt, ix, iz);
	promptText = interact ? units.Prompt(ix, iz) : NULL;               // ماذا يفعل كل مفتاح هنا؟
	for (int k = 0; k < 3; k++) keyText[k] = interact ? units.KeyPrompt(keys[k], ix, iz) : NULL;
	if (!controlPlayer)                                                // المركبة تُركب من عند اللاعب فقط ، لا من الكاميرا الحرة
		for (size_t i = 0; i < vehicles.size(); i++) if (promptText && vehicles[i]->Prompt(ix, iz) == promptText) promptText = NULL;

	// المنطقة الحالية: تُعرض باسمها 3.5 ثانية عند الدخول
	const char* zn = units.ZoneAt(ix, iz);
	if (!zn)
	{
		if (terrain.HeightAt(ix, iz) < -6.0f) zn = "Deep Trench";
		else if (ix > 22.0f && ix < 106.0f && iz > -86.0f && iz < -2.0f) zn = "Coral Reef";
		else zn = roads.OnRoad(ix, iz) ? "Conch Street" : "Bikini Bottom";
	}
	if (!zoneName || strcmp(zoneName, zn) != 0) { zoneName = zn; zoneTimer = 3.5f; Sound::PlayEffect("fx_chime.wav", 0.5f); }
	else if (zoneTimer > 0.0f) zoneTimer -= dt;

	// ---------- الصوت ----------
	bool inside = units.Contains(ix, iz);
	float tr = Clamp((-3.0f - terrain.HeightAt(ix, iz)) / 8.0f, 0.0f, 1.0f);          // عمق الخندق 0..1
	Sound::SetLoopVolume(chWater, 0.45f * (1.0f - 0.7f * tr) * (inside ? 0.3f : 1.0f));     // الماء يخفت داخل المباني
	Sound::SetLoopVolume(chTrench, 0.8f * tr);
	units.UpdateSounds(ix, iz, dt);

	if (controlPlayer && player.Stepped())                                  // خطوة: رمل في الخارج ، وخشب داخل المباني وعلى الأرصفة
	{
		bool wood = units.OnWood(player.X(), player.Z()) || roads.OnRoad(player.X(), player.Z());      // الطريق سطح صلب: خطوات الخشب
		char f[40]; sprintf(f, wood ? "fx_step_wood%d.wav" : "fx_step_sand%d.wav", 1 + (int)(Rand01(stepN * 5 + 1) * 2.99f));
		Sound::PlayEffect(f, wood ? 0.7f : 0.55f, 0.92f + 0.16f * Rand01(stepN * 5 + 2));
		stepN++;
	}
	bubbleTimer -= dt;                                                 // فقاعات عشوائية قريبة
	if (bubbleTimer <= 0.0f)
	{
		bubbleTimer = 1.5f + 3.0f * Rand01(bubbleN * 3 + 1); bubbleN++;
		char f[40]; sprintf(f, "fx_bubble%d.wav", 1 + bubbleN % 3);
		Sound::PlayEffect(f, 0.22f, 0.9f + 0.3f * Rand01(bubbleN * 3 + 2));
	}
}

void Scene::ApplyLights(float camX, float camZ)
{
	// داخل المبنى نخفّف ضوء الشمس (لا ظلال في OpenGL القديم) فيبرز ضوء المصابيح
	bool inside = units.Contains(camX, camZ);
	float k = inside ? 0.35f : 1.0f;
	lights[0].SetColor(0.8f * k, 0.9f * k, 1.0f * k);
	lights[0].Apply(0);

	units.ApplyLights(1, camX, camZ);                                  // أضواء المباني
}

void Scene::RenderResidents() const
{
	for (size_t i = 0; i < residents.size(); i++)
		if (WorldUnitsManager::InView(residents[i]->X(), 1.0f, residents[i]->Z(), 2.0f)) residents[i]->Render();
}

// انعكاس البحيرة: نرسم ما يظهر على سطحها فقط (السماء والضفاف والميناء والمركبات واللاعب والسكان) ثم لون الماء فوقه
void Scene::RenderLakeReflection(float camX, float camY, float camZ, float bright)
{
	float rx = camX, ry = camY, rz = camZ;
	lake.Reflect(rx, ry, rz);                                          // الكاميرا المنعكسة: السماء تتبعها
	lake.Begin();
	sky.Render(rx, ry, rz, bright);
	ApplyLights(camX, camZ);                                           // مواضع الأضواء تنعكس أيضاً
	lake.RenderBank();
	units.RenderOpaque(Lake::CX, Lake::CZ, 40.0f);
	RenderResidents();
	player.Draw();
	lake.End();
	ApplyLights(camX, camZ);
}

// انعكاس المرآة: داخل مبنى مغلق ، فلا يظهر فيها إلا المبنى نفسه والسكان واللاعب
void Scene::RenderMirror(const MirrorPlace& m, float camX, float camZ)
{
	m.mirror->Begin();
	ApplyLights(camX, camZ);
	units.RenderOpaque(m.unitX, m.unitZ, 1.0f);
	RenderResidents();
	player.Draw();
	Gfx::BeginTransparent();
	units.RenderTransparent(m.unitX, m.unitZ, 1.0f);
	Gfx::EndTransparent();
	m.mirror->End();
	ApplyLights(camX, camZ);
}

void Scene::Render(float camX, float camY, float camZ, PlayerView view, bool reflections)
{
	// الغمر المائي: كلما نزلت الكاميرا أسفل الصفر (الخندق) صار الماء أغمق وأكثف
	float d = Clamp((3.0f - camY) / 15.0f, 0.0f, 1.0f);
	Gfx::SetFogParams(0.04f - 0.03f * d, 0.30f - 0.24f * d, 0.50f - 0.36f * d, 0.018f + 0.012f * d);
	float bright = 1.0f - 0.75f * d;
	float hx = player.X() - camX, hy = player.Y() + (player.InVehicle() ? 0.7f : 1.6f) - camY, hz = player.Z() - camZ;
	if (view == BODY_FULL && hx * hx + hy * hy + hz * hz < 0.9f * 0.9f) view = BODY_HIDDEN;      // الكاميرا ملاصقة لرأسه (غرف ضيقة)

	sky.Render(camX, camY, camZ, bright);                              // 1) السماء أولاً (بلا عمق)

	terrain.Render(camX, camZ);                                        // 2) المعتم
	roads.Render();
	lake.RenderBank();
	units.RenderOpaque();
	for (size_t i = 0; i < mirrors.size(); i++) mirrors[i].mirror->RenderFrame();
	RenderResidents();
	fish.Render(camX, camZ);
	if (view != BODY_HIDDEN) player.Draw(view == BODY_FULL);

	terrain.RenderCaustics();                                          // 3) انعكاسات الضوء على القاع

	// 4) السطوح العاكسة (Stencil): لا نرسم المشهد مرة ثانية إلا إذا كان السطح ظاهراً
	bool lakeSeen = camY > Lake::LEVEL && WorldUnitsManager::InView(Lake::CX, 0, Lake::CZ, 22.0f) && fabsf(camX - Lake::CX) < 75.0f && fabsf(camZ - Lake::CZ) < 75.0f;
	if (reflections && lakeSeen) RenderLakeReflection(camX, camY, camZ, bright);
	if (reflections && units.Contains(camX, camZ))
		for (size_t i = 0; i < mirrors.size(); i++) if (mirrors[i].mirror->SeenFrom(camX, camY, camZ)) RenderMirror(mirrors[i], camX, camZ);
	lake.RenderWater(terrain.Ripples());

	Gfx::BeginTransparent();                                           // 5) الشفاف: ظلال التلامس وزجاج النوافذ ولمعة المرآة
	if (!player.InVehicle() && view != BODY_HIDDEN) SoftDisc(player.X(), GroundAt(player.X(), player.Z()) + 0.09f, player.Z(), 0.25f, 0.85f, 0.5f);      // ظل الشخصية
	for (size_t i = 0; i < residents.size(); i++) residents[i]->RenderShadow();
	units.RenderTransparent();
	for (size_t i = 0; i < mirrors.size(); i++) mirrors[i].mirror->RenderTint();
	Gfx::EndTransparent();
	water.Render(camX, camZ);                                          // سطح الماء
	bubbles.Render(camX, camZ);                                        // الفقاعات

	sky.RenderRays(bright);                                            // 6) أشعة الضوء
}
