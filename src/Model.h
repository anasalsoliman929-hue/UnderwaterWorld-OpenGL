// Model.h : تحميل مجسّمات OBJ بسيطة (للأجزاء الصغيرة فقط حسب شروط المشروع)
//   ObjModel m; m.Load("models/anchor.obj");   m.Draw();
// يدعم v / vt / vn / f (مثلثات أو أكثر) ويُنشئ Display List تلقائياً
#pragma once
#include "Common.h"
#include "Graphics.h"

class ObjModel
{
public:
	bool Load(const char* file, float scale = 1.0f);
	void Draw() const { list.Call(); }
	bool Loaded() const { return list.Valid(); }
	AABB bounds;                                    // صندوق محيط (لاستخدامه كعائق)
private:
	DisplayList list;
};
