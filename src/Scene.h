// Scene.h : العالم كله - السماء والأرض والمباني والشخصية والأضواء
#pragma once
#include "Common.h"
#include "Input.h"
#include "Camera.h"
#include "Collision.h"
#include "Graphics.h"
#include "Light.h"
#include "Model.h"
#include "Sound.h"
#include "Texture.h"
#include "Objects.h"

class Scene : public GroundSource
{
public:
	World       world;          // العوائق (تصادم الكاميرا والشخصية)
	ZoneManager zones;          // المناطق الأربع + صوت كل منطقة (تُعرَّف في مرحلة لاحقة)
	Light       lights[8];      // lights[0] = ضوء الشمس
	Player      player;         // اللاعب

	enum PlayerView { BODY_FULL, BODY_NO_HEAD, BODY_HIDDEN };                      // كيف يظهر اللاعب للكاميرا (في المرايا يظهر كاملاً دائماً)

	Scene() : promptText(NULL), zoneName(NULL), zoneTimer(0), chWater(-1), chTrench(-1), stepN(0), bubbleN(0), bubbleTimer(2.0f) { keyText[0] = keyText[1] = keyText[2] = NULL; for (int i = 0; i < 9; i++) places[i].on = false; }
	~Scene() { Shutdown(); }

	// ---------- ما يستعمله كل قسم في دالة تسجيله (تُستدعى قبل بناء العالم) ----------
	void AddUnit(HomeUnitBase* unit, float x, float y, float z, float yaw, float clearRadius) { units.Add(unit, x, y, z, yaw, clearRadius); }      // مبنى: موضعه ودورانه ونصف قطر أرضه الخالية من الديكور
	void AddVehicle(DrivableUnit* v, float x, float y, float z, float yaw);       // مركبة يقودها اللاعب
	void AddResident(Resident* r) { residents.push_back(r); }                     // ساكن بإحداثياته
	void AddMirror(float x, float y, float z, float yaw, float w, float h, float unitX, float unitZ);      // مرآة داخل المبنى الذي موضعه (unitX, unitZ)
	void AddPlace(int key, float x, float z, float heading);                      // مفتاح انتقال سريع 1..9
	void KeepClear(float x0, float z0, float x1, float z1) { terrain.ExcludeRect(x0, z0, x1, z1); }      // مستطيل بلا صخور ولا مرجان
	void OpenLakeGate() { lake.OpenGate(); }                                      // مدخل الرصيف في ضفة البحيرة

	void Init();                                                                  // مرة واحدة بعد تجهيز OpenGL
	void Update(float dt, const Input& in, bool controlPlayer, bool interact, float ix, float iz);   // (ix, iz) مكان التفاعل ، interact = false أثناء القيادة
	void Render(float camX, float camY, float camZ, PlayerView view = BODY_FULL, bool reflections = true);
	void ApplyLights(float camX, float camZ);                                     // بعد gluLookAt
	bool TeleportSpot(int i, float& px, float& pz, float& heading) const;          // المفتاح i+1 ، خطأ إن لم يُسجَّل
	DrivableUnit* TakeVehicleRequest();                                           // المركبة التي طلب اللاعب ركوبها في هذا الإطار (أو NULL)
	virtual float GroundAt(float x, float z) const;                               // ارتفاع الأرض: التضاريس أو أرضية مبنى/منحدر
	void Shutdown();                                                              // يحذف الـ Display Lists والسياق ما زال حياً

	const char* PromptText() const { return promptText; }                         // ماذا يفعل زر F الآن (أو NULL)
	const char* KeyText(char key) const { return keyText[key == 'Z' ? 0 : (key == 'X' ? 1 : 2)]; }     // نص قطعة البيت للمفتاح Z أو X أو C
	const char* ZoneName() const { return zoneName; }                             // اسم المنطقة الحالية
	float ZoneTimer() const { return zoneTimer; }                                 // يتناقص من 3.5 عند دخول منطقة جديدة

private:
	Skybox sky;
	Roads roads;                                                                  // الطرق والأرصفة والإنارة
	Terrain terrain;                                                              // القاع + صخور + مرجان + أعشاب + انعكاسات
	WaterSurface water;                                                           // سطح الماء
	Bubbles bubbles;                                                              // فقاعات صاعدة
	FishSchool fish;                                                              // أسماك تسبح
	Lake lake;                                                                    // بحيرة الميناء بسطحها العاكس
	struct MirrorPlace { Mirror* mirror; float unitX, unitZ; };
	std::vector<MirrorPlace> mirrors;                                             // المرايا ومبنى كل منها
	struct Place { float x, z, heading; bool on; };
	Place places[9];                                                              // أماكن الانتقال السريع
	const char* promptText;
	const char* keyText[3];
	const char* zoneName;
	float zoneTimer;
	int chWater, chTrench, stepN, bubbleN;                                        // الصوت: قنوات الماء والخندق وعدّادات الخطوات والفقاعات
	float bubbleTimer;
	WorldUnitsManager units;                                                      // كل المباني بأثاثها وشخصياتها

	std::vector<DrivableUnit*> vehicles;                                          // المركبات (تملكها units)
	std::vector<Resident*> residents;                                             // سكان القرية

	void RenderResidents() const;
	void RenderLakeReflection(float camX, float camY, float camZ, float bright);   // المشهد مرة ثانية داخل سطح الماء
	void RenderMirror(const MirrorPlace& m, float camX, float camZ);              // وداخل مرآة

	Scene(const Scene&);
	Scene& operator=(const Scene&);
};
