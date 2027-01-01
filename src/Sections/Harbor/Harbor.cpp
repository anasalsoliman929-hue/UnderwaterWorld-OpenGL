// Harbor.cpp : تسجيل قسم الشاطئ: الرصيف والمكتب والمنارة والصاروخ والمركبات المائية
//   يعتمد على الأصناف العامة (v1) فقط. يُستدعى من سطر واحد في Sections/Sections.cpp
#include "Common.h"
#include "Scene.h"
#include "Sections/Harbor/HarborUnit.h"
#include "Sections/Harbor/HarborKioskUnit.h"
#include "Sections/Harbor/WaterCraftUnit.h"

void AddHarbor(Scene& scene)
{
	TexClamp("harbor_map.bmp"); TexClamp("sign_harbor.tga");

	scene.OpenLakeGate();                                             // الرصيف يدخل البحيرة من ضفتها الشمالية
	scene.AddUnit(new HarborUnit(), -40, 0, 30, 0, 32);
	scene.AddUnit(new HarborKioskUnit(), -49.5f, 0, 25.5f, 90, 0);    // مكتب الميناء: بابه نحو الممشى الخشبي

	scene.AddVehicle(new SubmarineUnit(), -44.4f, Lake::LEVEL, 45.5f, 180);      // المراسي: الغواصة غرب الرصيف
	scene.AddVehicle(new TugboatUnit(), -31.5f, Lake::LEVEL, 55.7f, -90);        // والقاطرة والطوف جنوبه
	scene.AddVehicle(new RaftUnit(), -38.8f, Lake::LEVEL, 55.6f, -90);

	scene.AddResident(new SeahorseResident(-31.2f, 51.3f, 180, 0.25f, 0.70f, 0.60f));  // على ذراع الرصيف
	scene.AddResident(new SnailResident(-46.5f, 34.0f, 180, 0.95f, 0.75f, 0.30f));     // ينظر إلى البحيرة

	scene.AddPlace(4, -40, 12, 180);
}
