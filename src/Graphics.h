// Graphics.h : مواد ، Display List ، ضباب الماء ، شفافية
#pragma once
#include "Common.h"
#include "Collision.h"

// مادة: لون + لمعان + توهج. استدعِ Apply() قبل الرسم
// (glColor يتحكم باللون لأن GL_COLOR_MATERIAL مفعّل)
struct Material
{
	float diffuse[4], specular[4], emission[4], shininess;
	Material(float r = 0.8f, float g = 0.8f, float b = 0.8f, float a = 1.0f, float spec = 0.2f, float shin = 20.0f)
	{
		diffuse[0] = r; diffuse[1] = g; diffuse[2] = b; diffuse[3] = a;
		specular[0] = specular[1] = specular[2] = spec; specular[3] = 1;
		emission[0] = emission[1] = emission[2] = 0; emission[3] = 1;
		shininess = shin;
	}
	void SetEmission(float r, float g, float b) { emission[0] = r; emission[1] = g; emission[2] = b; }
	void Apply() const
	{
		glColor4fv(diffuse);
		glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
		glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emission);
		glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
	}
};

// Display List: سجّل الرسم مرة واحدة ثم نفّذه بسرعة
//   list.Begin(); ...رسم...; list.End();      وفي كل إطار: list.Call();
class DisplayList
{
public:
	DisplayList() : id(0) {}
	~DisplayList() { Delete(); }
	void Begin() { Delete(); id = glGenLists(1); glNewList(id, GL_COMPILE); }
	void End() { glEndList(); }
	void Call() const { if (id) glCallList(id); }
	bool Valid() const { return id != 0; }
	void Delete() { if (id) { glDeleteLists(id, 1); id = 0; } }
private:
	GLuint id;
	DisplayList(const DisplayList&);
	DisplayList& operator=(const DisplayList&);
};

namespace Gfx
{
	void SetupDefaultState();                                   // إعدادات OpenGL الأساسية
	void SetUnderwaterFog(float r, float g, float b, float density);   // ضباب مائي + لون الخلفية
	void SetFogParams(float r, float g, float b, float density);   // يغيّر لون/كثافة الضباب (والخلفية) دون تفعيله
	void EnableFog(bool on);
	void BeginTransparent();                                    // قبل رسم الزجاج/الأجسام الشفافة (ارسمها بعد المعتمة)
	void EndTransparent();
	void DrawCube(float size);                                  // مكعب بمركز (0,0,0) مع Normals وإحداثيات صورة
}
