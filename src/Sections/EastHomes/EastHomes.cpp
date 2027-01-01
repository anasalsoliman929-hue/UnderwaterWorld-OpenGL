// EastHomes.cpp : تسجيل قسم البيوت الشرقية: قبة ساندي والمرساة والعوّامة
//   يعتمد على الأصناف العامة (v1) فقط. يُستدعى من سطر واحد في Sections/Sections.cpp
#include "Common.h"
#include "Scene.h"
#include "Sections/EastHomes/SandyTreedomeUnit.h"
#include "Sections/EastHomes/KrabsAnchorUnit.h"
#include "Sections/EastHomes/PuffBuoyUnit.h"

void AddEastHomes(Scene& scene)
{
	Tex("grass.bmp"); TexClamp("chalkboard.bmp"); TexClamp("sign_puff.tga");

	scene.AddUnit(new SandyTreedomeUnit(), 1, 0, -33, 0, 14);
	scene.AddUnit(new KrabsAnchorUnit(), 32, 0, 12.5f, 180, 9);
	scene.AddUnit(new PuffBuoyUnit(), 54, 0, 13.5f, 180, 9);
	scene.KeepClear(57, 8, 79, 32);                                   // ساحة التدريب بجانب العوّامة

	scene.AddResident(new FishResident(25.5f, 7.4f, 0, 0.95f, 0.70f, 0.25f));          // قرب المرساة

	scene.AddPlace(6, 1, -16, 0);                                     // قبة ساندي
	scene.AddPlace(8, 32, 1.5f, 180);                                 // المرساة
	scene.AddPlace(9, 54, 1.5f, 180);                                 // العوّامة
}
