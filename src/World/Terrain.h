// Terrain.h : التضاريس والصخور والمرجان والأعشاب والانعكاسات
#pragma once
#include "Common.h"
#include "Collision.h"
#include "Graphics.h"
#include "Core/DrawUtils.h"

// ============================================================
//  التضاريس
//  HeightAt(x, z): ارتفاع القاع، يُستخدم للرسم والتصادم وارتفاع الشخصية.
//  القرية مسطحة تماماً، وخارجها: كثبان رملية + تلال + خندق عميق.
//  الديكور: صخور (بتصادم) + مرجان (Display List) + أعشاب تتمايل (تُرسم كل إطار).
//  Caustics: نسيج مولَّد بالكود + توليد إحداثيات النسيج (TexGen) ويتحرك بمصفوفة النسيج.
// ============================================================
struct Spot { float x, z, r; };
struct RectEx { float x0, z0, x1, z1; };
struct Weed { float x, y, z, phase, h, r, g, b; };

class Terrain : public HeightField
{
public:
	Terrain() : time(0), tex(0) {}
	void Exclude(float x, float z, float r) { Spot s = {x, z, r}; ex.push_back(s); }   // لا ديكور داخل هذه الدائرة
	void ExcludeRect(float x0, float z0, float x1, float z1) { RectEx r = {x0, z0, x1, z1}; exr.push_back(r); }   // ولا داخل هذا المستطيل (الطرق)
	void Update(float dt) { time += dt; }

	void Init(World& world);                    // بعد استدعاء Exclude للمباني
	void Shutdown() { ground.Delete(); rocks.Delete(); corals.Delete(); if (tex) { glDeleteTextures(1, &tex); tex = 0; } }

	GLuint Ripples() const { return tex; }        // نسيج التموجات (يستعمله سطح البحيرة أيضاً)
	virtual float HeightAt(float x, float z) const;

	void Render(float cx, float cz) const;        // المعتم: الأرض + الصخور + المرجان + الأعشاب

	// انعكاسات الضوء على القاع: نرسم الأرض مرتين بالجمع (توهج) بنسيجين يتحركان باتجاهين مختلفين
	void RenderCaustics() const;

private:
	DisplayList ground, rocks, corals;
	std::vector<Spot> ex;
	std::vector<RectEx> exr;
	std::vector<Weed> weeds;
	float time;
	GLuint tex;

	static float Hill(float x, float z, float cx, float cz, float r) { float dx = x - cx, dz = z - cz; return expf(-(dx * dx + dz * dz) / (r * r)); }

	static float RectDist(float x, float z, float x0, float x1, float z0, float z1);     // البعد عن مستطيل
	static float VillageDist(float x, float z) { return RectDist(x, z, -40, 40, -48, 14); }               // القرية
	static float FlatDist(float x, float z);                                                              // أقرب منطقة مسطحة: القرية أو الميناء أو الحديقة
	bool Clear(float x, float z, float pad) const;

	// رأس من شبكة الأرض: Normal من فروق الارتفاع + لون حسب الميل والعمق
	void Vert(float x, float z, int gi, int gj) const;

	void BuildMesh();

	// نسيج الانعكاسات: شبكة خطوط مضيئة قابلة للتكرار (كل الترددات صحيحة فلا تظهر حدود)
	void BuildTexture();

	// صخور متناثرة خارج القرية (لها تصادم)
	void BuildRocks(World& world);

	// مرجان: 3 أنواع (متفرع، قبة، أنابيب) - أغلبها في منطقة الشعاب شرقاً
	void BuildCorals();

	void BuildWeeds();

	// كل عشبة: 3 شفرات تتمايل بجيب الزمن (الطرف يتحرك أكثر من الجذر)
	void DrawWeeds(float cx, float cz) const;
};
