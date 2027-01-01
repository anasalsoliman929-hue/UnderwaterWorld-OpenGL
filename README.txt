# UnderwaterWorld – Phase 2
### 3D Underwater World | C++ & OpenGL

مشروع برمجي لإنشاء عالم ثلاثي الأبعاد تحت الماء باستخدام C++ وOpenGL التقليدي (Legacy OpenGL)، دون الاعتماد على مكتبات خارجية أو نماذج ثلاثية الأبعاد جاهزة.

## AI Assistance Disclosure
تم الاستعانة بأداة Claude من Anthropic في تطوير أجزاء من المشروع، بما يشمل بعض الأصناف العامة والمباني والشخصيات والمركبات ومولدات الخامات والأصوات وتقسيم المشروع إلى إصدارات. لا يحتوي المشروع على نماذج ثلاثية الأبعاد جاهزة أو مكتبات خارجية. تقع مسؤولية مراجعة الكود وفهمه واختباره والاستعداد لمناقشته على أعضاء فريق المشروع، وفق متطلبات المقرر.

## Project Versions

يتكون المشروع من ستة إصدارات تراكمية، بحيث يضيف كل إصدار قسماً جديداً إلى الإصدار السابق.

| Version | Section | Features |
|---|---|---|
| V1 | Core World | الأصناف العامة، الأرضية، البحيرة، الطرق والإنارة، الأعشاب، المرجان، الفقاعات، الأسماك والسماء |
| V2 | WestHomes | منزل الأناناس، صخرة باتريك، منزل شفيق |
| V3 | EastHomes | قبة ساندي، المرساة، العوّامة |
| V4 | Restaurants | المطعمان، الساحة، السيارة الزرقاء |
| V5 | AmusementPark | مدينة الألعاب، السور، صالة الألعاب |
| V6 | Harbor | الرصيف، مكتب الميناء، المنارة، الصاروخ والمركبات المائية |

رقم الإصدار الحالي محفوظ في `VERSION.txt`.

## Requirements & Installation

**Development Environment:** Visual Studio 2012

1. فك ضغط ملفات المشروع.
2. افتح `UnderwaterWorld.sln`.
3. اختر `Build > Rebuild Solution`.
4. شغّل المشروع باستخدام `Ctrl + F5`.

**For newer Visual Studio versions:**
- انقر بزر الفأرة الأيمن على Solution.
- اختر `Retarget Solution`.
- نفّذ `Rebuild Solution`.

## Controls

### Character Movement
| Key | Action |
|---|---|
| W / S | المشي للأمام والخلف |
| A / D | الدوران |
| Shift | الجري |
| Space | القفز |
| Mouse + Drag | تحريك زاوية النظر |
| F | التفاعل مع العناصر وركوب المركبات |
| Tab | التبديل بين أوضاع الكاميرا |

### Interactive House Elements
داخل المنازل الستة:

| Key | Action |
|---|---|
| Z | المصباح |
| X | الستارة |
| C | المسجّل |

### Quick Navigation
| Key | Destination |
|---|---|
| 1 | المنازل |
| 2 | مطعم السلطع |
| 3 | مدينة الألعاب |
| 4 | الميناء |
| 5 | منزل شفيق |
| 6 | قبة ساندي |
| 7 | Chum Bucket |
| 8 | المرساة |
| 9 | العوّامة |

تعمل نقاط الانتقال عند إضافة القسم المرتبط بها إلى المشروع.

### Vehicle Controls
| Key | Action |
|---|---|
| F | ركوب المركبة / الخروج |
| W / S | التسارع / الرجوع |
| A / D | الانعطاف |
| Tab | تغيير منظور القيادة |

### General Controls
| Key | Action |
|---|---|
| F1 | لوحة التحكم بالمفاتيح |
| F2 | Wireframe Mode |
| F3 | Fog |
| F4 | Collision Boxes |
| M | كتم الصوت |
| Esc | الخروج |

## Project Architecture

```text
UnderwaterWorld/
│
├── src/
│   ├── main.cpp
│   ├── Game
│   ├── Scene
│   ├── Camera
│   ├── Collision
│   ├── Sound
│   ├── Texture
│   ├── Light
│   └── Graphics
│
├── src/Core/
│   ├── HomeUnitBase
│   ├── HouseUnitBase
│   ├── HouseItems
│   ├── UnitDoor
│   ├── WorldUnitsManager
│   ├── Hud
│   └── DrawUtils
│
├── src/Characters/
│   ├── Player
│   ├── Diver
│   ├── CharacterBase
│   └── Resident
│
├── src/Vehicles/
│   └── DrivableUnit
│
├── src/World/
│   ├── Terrain
│   ├── Lake
│   ├── Reflector
│   ├── Mirror
│   ├── Roads
│   ├── Skybox
│   ├── WaterSurface
│   ├── Bubbles
│   └── FishSchool
│
├── src/Sections/
│   ├── Sections.cpp
│   ├── WestHomes/
│   ├── EastHomes/
│   ├── Restaurants/
│   ├── AmusementPark/
│   └── Harbor/
│
├── textures/
├── sounds/
├── tools/
└── docs/
    ├── sections/
    └── WORK_SPLIT.md
```

## Modular Section Architecture

يعتمد تصميم المشروع على تقسيم العالم إلى أقسام مستقلة لتسهيل التطوير والصيانة.

لإضافة قسم جديد:

1. إنشاء مجلد داخل `src/Sections/<SectionName>/` يحتوي على المباني والشخصيات والمركبات الخاصة بالقسم.
2. إنشاء ملف `<SectionName>.cpp` يحتوي على دالة `Add<SectionName>(Scene& scene)`.
3. إضافة استدعاء القسم إلى `src/Sections/Sections.cpp`.
4. إضافة ملفات القسم إلى إعدادات المشروع `vcxproj`.

تعتمد الأقسام على الأصناف الأساسية الموجودة في V1، ولا تعتمد على ملفات الأقسام الأخرى. يمكن إزالة أي قسم من المشهد بحذف تسجيله دون التأثير على بقية الأقسام.

### Available Scene Functions

```cpp
AddUnit()
AddVehicle()
AddResident()
AddMirror()
AddPlace()
KeepClear()
OpenLakeGate()
```

## Asset Generation

يحتوي مجلد `tools/` على سكربتات Python المسؤولة عن توليد الأصول المستخدمة في المشروع:

- `make_*.py`: توليد الخامات والأصوات المشتركة.
- `textures_<section>.py`: توليد خامات الأقسام.
- `sounds_<section>.py`: توليد أصوات الأقسام.

## Documentation

يحتوي مجلد `docs/sections/` على وثائق كل إصدار:

- `vN_FILES.md`: الملفات المضافة والمعدلة.
- `vN_EXPLAIN.md`: شرح مكونات الإصدار.

كما يحتوي `docs/WORK_SPLIT.md` على توثيق تقسيم العمل.

## Customization

يمكن تغيير مواقع المباني والمراسي والسكان من خلال تعديل إحداثياتها داخل دالة تسجيل القسم الخاص بها.

تتبع عناصر الرسم والتصادم والإضاءة والتفاعل مواقع العناصر بعد تعديل إحداثياتها.
