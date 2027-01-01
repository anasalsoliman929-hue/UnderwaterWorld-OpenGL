// Collision.h : صناديق التصادم (AABB) وعالم التصادم
#pragma once
#include "Common.h"

struct AABB
{
	float minx, miny, minz, maxx, maxy, maxz;
	bool on;                                  // مفعّل؟ (الأبواب تعطّل صندوقها عند الفتح)
	AABB() : minx(0), miny(0), minz(0), maxx(0), maxy(0), maxz(0), on(true) {}
	AABB(float x0, float y0, float z0, float x1, float y1, float z1) : minx(x0), miny(y0), minz(z0), maxx(x1), maxy(y1), maxz(z1), on(true) {}
	bool Contains(float x, float y, float z) const { return x >= minx && x <= maxx && y >= miny && y <= maxy && z >= minz && z <= maxz; }
	void Center(float& x, float& y, float& z) const { x = (minx + maxx) / 2; y = (miny + maxy) / 2; z = (minz + maxz) / 2; }
};

// حقل ارتفاعات (التضاريس): يرجع ارتفاع الأرض عند (x, z). World يمنع الكرة من دخول الأرض
class HeightField
{
public:
	virtual ~HeightField() {}
	virtual float HeightAt(float x, float z) const = 0;
};

// مجموعة العوائق: كرة اللاعب/الكاميرا تُدفع خارج أي صندوق تدخله
class World
{
public:
	World() : ground(NULL) {}
	void SetGround(const HeightField* g) { ground = g; }
	void Clear() { boxes.clear(); }
	// الإضافة ترجع رقم الصندوق (للتحكم به لاحقاً بـ SetBoxEnabled)
	int AddBox(float x0, float y0, float z0, float x1, float y1, float z1) { boxes.push_back(AABB(x0, y0, z0, x1, y1, z1)); return (int)boxes.size() - 1; }
	int AddBox(const AABB& b) { boxes.push_back(b); return (int)boxes.size() - 1; }
	// صندوق بمركز وأنصاف أبعاد
	int AddBoxC(float cx, float cy, float cz, float hx, float hy, float hz) { return AddBox(cx - hx, cy - hy, cz - hz, cx + hx, cy + hy, cz + hz); }

	void SetBox(int id, const AABB& b) { if (id >= 0 && id < (int)boxes.size()) { bool on = boxes[id].on; boxes[id] = b; boxes[id].on = on; } }     // لصندوق يتحرك (مركبة)
	float GroundHeight(float x, float z) const { return ground ? ground->HeightAt(x, z) : 0.0f; }

	void SetBoxEnabled(int id, bool on) { if (id >= 0 && id < (int)boxes.size()) boxes[id].on = on; }

	// هل تلمس الكرة أي عائق مفعّل؟ (بدون تحريكها)
	bool Hits(float x, float y, float z, float r) const;

	// تدفع الكرة (مركز x,y,z ونصف قطر r) خارج العوائق. ترجع true إن حدث تصادم
	bool ResolveSphere(float& x, float& y, float& z, float r) const;

	// رسم الصناديق كإطارات (للتأكد من أماكن العوائق) - مفتاح F4
	void DrawDebug() const;

	int Count() const { return (int)boxes.size(); }
private:
	std::vector<AABB> boxes;
	const HeightField* ground;
};
