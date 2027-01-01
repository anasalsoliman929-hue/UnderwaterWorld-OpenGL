#include "Common.h"
#include "Core/WorldUnitsManager.h"
#include "Core/DrawUtils.h"
#include "World/Terrain.h"

void WorldUnitsManager::Add(HomeUnitBase* unit, float x, float y, float z, float yawDeg, float clearRadius)
{
	Entry e = {unit, x, y, z, yawDeg, clearRadius};
	units.push_back(e);
}

void WorldUnitsManager::ClearTerrain(Terrain& terrain) const
{
	for (size_t i = 0; i < units.size(); i++) terrain.Exclude(units[i].x, units[i].z, units[i].clearRadius);
}

void WorldUnitsManager::Init(World& world)
{
	for (size_t i = 0; i < units.size(); i++)
	{
		const Entry& e = units[i];
		e.unit->Init(e.x, e.y, e.z, e.yawDeg);
		e.unit->RegisterColliders(world);
	}
}

void WorldUnitsManager::Clear()
{
	for (size_t i = 0; i < units.size(); i++) delete units[i].unit;
	units.clear();
}

void WorldUnitsManager::Update(float dt, float x, float z) { for (size_t i = 0; i < units.size(); i++) { units[i].unit->SetVisitor(x, z); units[i].unit->Update(dt); } }
void WorldUnitsManager::UpdateSounds(float x, float z, float dt) { for (size_t i = 0; i < units.size(); i++) units[i].unit->UpdateSounds(x, z, dt); }
bool WorldUnitsManager::InView(float x, float y, float z, float r)       // الكرة مقابل المستوى خلف الكاميرا والمستويين الجانبيين
{
	float m[16], p[16];
	glGetFloatv(GL_MODELVIEW_MATRIX, m); glGetFloatv(GL_PROJECTION_MATRIX, p);
	float ex = m[0] * x + m[4] * y + m[8] * z + m[12], ez = -(m[2] * x + m[6] * y + m[10] * z + m[14]);      // ez: البعد أمام الكاميرا
	return ez > -r && fabsf(ex) * p[0] < ez + r * sqrtf(p[0] * p[0] + 1.0f);
}
bool WorldUnitsManager::Visible(const HomeUnitBase& unit)
{
	float x, y, z, r = unit.Extent();
	unit.Position(x, y, z);
	return r <= 0.0f || InView(x, y, z, r);
}
static bool Near(float ax, float az, float bx, float bz, float range) { return (ax - bx) * (ax - bx) + (az - bz) * (az - bz) <= range * range; }

// الموضع الحالي من الوحدة نفسها لأن المركبات تتحرك
void WorldUnitsManager::RenderOpaque(float x, float z, float range) const
{
	for (size_t i = 0; i < units.size(); i++)
	{
		float ux, uy, uz; units[i].unit->Position(ux, uy, uz);
		if (Near(ux, uz, x, z, range) && Visible(*units[i].unit)) units[i].unit->Render();
	}
}
void WorldUnitsManager::RenderTransparent(float x, float z, float range) const
{
	for (size_t i = 0; i < units.size(); i++)
	{
		float ux, uy, uz; units[i].unit->Position(ux, uy, uz);
		if (Near(ux, uz, x, z, range) && Visible(*units[i].unit)) units[i].unit->RenderTransparent();
	}
}

void WorldUnitsManager::ApplyLights(int firstId, float camX, float camZ) const
{
	std::vector<Light*> on;
	std::vector<float> d2;                                       // البعد عن الكاميرا (الضوء البقعي بعيد المدى فله الأولوية دائماً)
	for (size_t i = 0; i < units.size(); i++)
	{
		Light* l[2] = {units[i].unit->GetLight(), units[i].unit->GetLight2()};
		for (int k = 0; k < 2; k++)
		{
			if (!l[k] || !l[k]->enabled) continue;
			float dx = l[k]->pos[0] - camX, dz = l[k]->pos[2] - camZ;
			on.push_back(l[k]);
			d2.push_back(l[k]->type == Light::SPOT ? 0.0f : dx * dx + dz * dz);
		}
	}
	while ((int)on.size() > 8 - firstId)                         // نحذف الأبعد حتى يكفي العدد
	{
		size_t worst = 0;
		for (size_t i = 1; i < d2.size(); i++) if (d2[i] > d2[worst]) worst = i;
		on.erase(on.begin() + worst); d2.erase(d2.begin() + worst);
	}
	int id = firstId;
	for (size_t i = 0; i < on.size(); i++) on[i]->Apply(id++);
	for (; id < 8; id++) glDisable(GL_LIGHT0 + id);
}

bool WorldUnitsManager::Interact(float x, float z)
{
	for (size_t i = 0; i < units.size(); i++) if (units[i].unit->Interact(x, z)) return true;
	return false;
}
const char* WorldUnitsManager::Prompt(float x, float z) const
{
	for (size_t i = 0; i < units.size(); i++) { const char* p = units[i].unit->Prompt(x, z); if (p) return p; }
	return NULL;
}
bool WorldUnitsManager::PressKey(char key, float x, float z)
{
	for (size_t i = 0; i < units.size(); i++) if (units[i].unit->PressKey(key, x, z)) return true;
	return false;
}
const char* WorldUnitsManager::KeyPrompt(char key, float x, float z) const
{
	for (size_t i = 0; i < units.size(); i++) { const char* p = units[i].unit->KeyPrompt(key, x, z); if (p) return p; }
	return NULL;
}
const char* WorldUnitsManager::ZoneAt(float x, float z) const
{
	for (size_t i = 0; i < units.size(); i++) { const char* p = units[i].unit->ZoneAt(x, z); if (p) return p; }
	return NULL;
}
bool WorldUnitsManager::Contains(float x, float z) const
{
	for (size_t i = 0; i < units.size(); i++) if (units[i].unit->Contains(x, z)) return true;
	return false;
}
bool WorldUnitsManager::OnWood(float x, float z) const
{
	for (size_t i = 0; i < units.size(); i++) if (units[i].unit->OnWood(x, z)) return true;
	return false;
}
float WorldUnitsManager::FloorAt(float x, float z) const
{
	float f = -1000.0f;
	for (size_t i = 0; i < units.size(); i++) f = MaxF(f, units[i].unit->FloorAt(x, z));
	return f;
}
