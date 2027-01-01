// WorldUnitsManager.h : يملك كل الوحدات المكانية ويستدعي تهيئتها وتحديثها ورسمها وتصادمها وتفاعلها
//   units.Add(new PineappleHomeUnit(), -28, 0, -12, 0, 10);   // الموضع والدوران ونصف قطر المنطقة الخالية من الديكور
#pragma once
#include "Common.h"
#include "Core/HomeUnitBase.h"

class Terrain;

class WorldUnitsManager
{
public:
	WorldUnitsManager() {}
	~WorldUnitsManager() { Clear(); }

	void Add(HomeUnitBase* unit, float x, float y, float z, float yawDeg, float clearRadius);    // يصبح مالكاً للوحدة
	void ClearTerrain(Terrain& terrain) const;                   // لا صخور ولا مرجان حول المباني (قبل Terrain::Init)
	void Init(World& world);                                     // يهيّئ كل الوحدات ويسجّل تصادمها
	void Clear();

	void Update(float dt, float x, float z);                     // (x, z) موضع اللاعب
	void UpdateSounds(float x, float z, float dt);
	// (x, z, range): الوحدات القريبة من نقطة فقط (للانعكاسات). بلا معاملات: كل الوحدات
	void RenderOpaque(float x = 0, float z = 0, float range = 1e9f) const;
	void RenderTransparent(float x = 0, float z = 0, float range = 1e9f) const;
	static bool InView(float x, float y, float z, float r);      // هل الكرة ضمن مجال الكاميرا الحالية؟
	void ApplyLights(int firstId, float camX, float camZ) const; // OpenGL يسمح بـ 8 أضواء: نختار الأقرب للكاميرا

	bool Interact(float x, float z);                             // أول وحدة تستجيب لزر F
	const char* Prompt(float x, float z) const;
	bool PressKey(char key, float x, float z);                   // قطع البيوت: Z و X و C
	const char* KeyPrompt(char key, float x, float z) const;
	const char* ZoneAt(float x, float z) const;
	bool Contains(float x, float z) const;
	bool OnWood(float x, float z) const;
	float FloorAt(float x, float z) const;                       // أعلى أرضية عند النقطة أو -1000

private:
	static bool Visible(const HomeUnitBase& unit);
	struct Entry { HomeUnitBase* unit; float x, y, z, yawDeg, clearRadius; };
	std::vector<Entry> units;

	WorldUnitsManager(const WorldUnitsManager&);
	WorldUnitsManager& operator=(const WorldUnitsManager&);
};
