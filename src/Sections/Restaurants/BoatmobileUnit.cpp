#include "Common.h"
#include "Sections/Restaurants/BoatmobileUnit.h"
#include "Core/DrawUtils.h"

static const float LIFT = 0.04f;                                     // سماكة الطريق فوق التضاريس

void BoatmobileUnit::Build()
{
	seatY = 0.80f; seatZ = 0.24f;
	BuildHull(0.12f, 0.55f, 0.70f);
	StartEngine("loop_tug.wav");
}

void BoatmobileUnit::Settle(float dt)
{
	MoveTo(x, world->GroundHeight(x, z) + LIFT, z, yawDeg);
	Roll(dt);
}

void BoatmobileUnit::Leave(float& px, float& pz, float& heading)
{
	Stop();
	const float side[6][2] = {{-2.2f, 0}, {2.2f, 0}, {0, 3.2f}, {0, -3.8f}, {-2.6f, 2.8f}, {2.6f, 2.8f}};     // يسار ، يمين ، خلف ، أمام...
	float c = cosf(yawDeg * DEG2RAD), n = sinf(yawDeg * DEG2RAD);
	heading = -yawDeg;
	for (int k = 0; k < 6; k++)
	{
		px = x + side[k][0] * c + side[k][1] * n; pz = z + side[k][1] * c - side[k][0] * n;
		if (!world->Hits(px, world->GroundHeight(px, pz) + 0.95f, pz, 0.7f)) return;
	}
}
