// AmusementPark.cpp : تسجيل قسم مدينة الألعاب والسور والصالة
//   يعتمد على الأصناف العامة (v1) فقط. يُستدعى من سطر واحد في Sections/Sections.cpp
#include "Common.h"
#include "Scene.h"
#include "Sections/AmusementPark/AmusementParkUnit.h"

void AddAmusementPark(Scene& scene)
{
	Tex("tiles.bmp"); TexClamp("arcade1.bmp"); TexClamp("arcade2.bmp"); TexClamp("sign_park.tga"); TexClamp("sign_arcade.tga");

	scene.AddUnit(new AmusementParkUnit(), 50, 0, -40, 0, 24);
	scene.KeepClear(28, -64, 72, -22);                                // داخل السور
	scene.AddMirror(44.65f, 1.65f, -49.98f, 180, 2.6f, 2.4f, 50, -40);      // على الجدار الأمامي للصالة من الداخل ، داخل المبنى الذي في (50, -40)

	scene.AddResident(new SeahorseResident(43.0f, -7.8f, 180, 0.55f, 0.40f, 0.85f));   // في الطريق إلى المدينة
	scene.AddResident(new FishResident(56.2f, -21.5f, 180, 0.90f, 0.40f, 0.55f));      // عند المدخل
	scene.AddResident(new FishResident(44.8f, -55.6f, 0, 0.45f, 0.80f, 0.40f));        // داخل الصالة: اثنان فقط من نوعين
	scene.AddResident(new SeahorseResident(50.7f, -53.0f, -90, 0.95f, 0.45f, 0.45f));

	scene.AddPlace(3, 50, -14, 0);
}
