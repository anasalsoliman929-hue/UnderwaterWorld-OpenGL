// WestHomes.cpp : تسجيل قسم البيوت الغربية: الأناناس وصخرة باتريك وبيت شفيق
//   يعتمد على الأصناف العامة (v1) فقط. يُستدعى من سطر واحد في Sections/Sections.cpp
#include "Common.h"
#include "Scene.h"
#include "Sections/WestHomes/PineappleHomeUnit.h"
#include "Sections/WestHomes/PatrickRockUnit.h"
#include "Sections/WestHomes/SquidwardMoaiUnit.h"

void AddWestHomes(Scene& scene)
{
	Tex("pineapple.bmp"); Tex("rock_brown.bmp"); Tex("moai.bmp"); TexClamp("paint_squid.bmp");      // خامات القسم قبل بناء أي Display List

	scene.AddUnit(new PineappleHomeUnit(), -28, 0, -12, 0, 10);       // x, y, z, yaw, نصف قطر الأرض الخالية
	scene.AddUnit(new PatrickRockUnit(), -10, 0, -12, 0, 11);
	scene.AddUnit(new SquidwardMoaiUnit(), -9, 0, 13, 180, 8);        // في الجهة المقابلة من الشارع

	scene.AddResident(new FishResident(-20.5f, -7.4f, 180, 0.30f, 0.70f, 0.85f));      // x, z, yaw, اللون
	scene.AddResident(new SnailResident(-20.0f, 7.6f, 0, 0.90f, 0.45f, 0.30f));

	scene.AddPlace(1, -19, 1.5f, 0);                                  // مفتاح 1: أمام البيوت
	scene.AddPlace(5, -9, 1.5f, 180);                                 // مفتاح 5: بيت شفيق
}
