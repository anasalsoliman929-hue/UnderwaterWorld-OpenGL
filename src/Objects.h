// Objects.h : نقطة تجميع للأصناف العامة فقط (لا رسم هنا ، ولا ذكر لأي قسم). التفاصيل في ملف كل صنف:
//   Core/        أدوات الرسم ، الأبواب ، أب المباني HomeUnitBase ، أب البيوت HouseUnitBase ، مدير الوحدات ، الواجهة Hud
//   Characters/  اللاعب Player ، أب الشخصيات CharacterBase ، سكان القرية Resident
//   Vehicles/    DrivableUnit أب كل ما يقوده اللاعب
//   World/       السماء والتضاريس والطرق والماء والأسماك ، والبحيرة والمرآة (Reflector)
//   Sections/    الأقسام: كل قسم في مجلده بمبانيه وشخصياته ، ويضيف نفسه إلى المشهد بسطر واحد في Sections/Sections.cpp
#pragma once
#include "Core/DrawUtils.h"
#include "Core/Door.h"
#include "Core/HomeUnitBase.h"
#include "Core/HouseUnitBase.h"
#include "Core/UnitDoor.h"
#include "Core/WorldUnitsManager.h"
#include "Core/Hud.h"

#include "Characters/CharacterBase.h"
#include "Characters/Player.h"
#include "Characters/Resident.h"

#include "Vehicles/DrivableUnit.h"

#include "World/Skybox.h"
#include "World/Terrain.h"
#include "World/Lake.h"
#include "World/Mirror.h"
#include "World/Roads.h"
#include "World/WaterSurface.h"
#include "World/Bubbles.h"
#include "World/FishSchool.h"
