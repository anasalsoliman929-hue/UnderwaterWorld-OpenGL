#include "Common.h"
#include "Collision.h"

bool World::ResolveSphere(float& x, float& y, float& z, float r) const
{
	bool hit = false;
	for (int pass = 0; pass < 3; pass++)                       // عدة تمريرات لحالة الزوايا بين صندوقين
	{
		for (size_t i = 0; i < boxes.size(); i++)
		{
			const AABB& b = boxes[i];
			if (!b.on) continue;
			float cx = Clamp(x, b.minx, b.maxx), cy = Clamp(y, b.miny, b.maxy), cz = Clamp(z, b.minz, b.maxz);
			float dx = x - cx, dy = y - cy, dz = z - cz;
			float d2 = dx * dx + dy * dy + dz * dz;
			if (d2 >= r * r) continue;
			hit = true;
			if (d2 > 1e-8f)                                    // المركز خارج الصندوق: ادفع على امتداد الخط بينهما
			{
				float d = sqrtf(d2), k = (r - d) / d;
				x += dx * k; y += dy * k; z += dz * k;
			}
			else                                               // المركز داخل الصندوق: اخرج من أقرب وجه
			{
				float e[6] = {x - b.minx, b.maxx - x, y - b.miny, b.maxy - y, z - b.minz, b.maxz - z};
				int m = 0;
				for (int k = 1; k < 6; k++) if (e[k] < e[m]) m = k;
				switch (m)
				{
				case 0: x = b.minx - r; break;  case 1: x = b.maxx + r; break;
				case 2: y = b.miny - r; break;  case 3: y = b.maxy + r; break;
				case 4: z = b.minz - r; break;  case 5: z = b.maxz + r; break;
				}
			}
		}
	}
	if (ground)                                                    // لا تنزل الكرة تحت التضاريس
	{
		float gh = ground->HeightAt(x, z) + r;
		if (y < gh) { y = gh; hit = true; }
	}
	return hit;
}

bool World::Hits(float x, float y, float z, float r) const
{
	if (ground && y - r < ground->HeightAt(x, z)) return true;
	for (size_t i = 0; i < boxes.size(); i++)
	{
		const AABB& b = boxes[i];
		if (!b.on) continue;
		float dx = x - Clamp(x, b.minx, b.maxx), dy = y - Clamp(y, b.miny, b.maxy), dz = z - Clamp(z, b.minz, b.maxz);
		if (dx * dx + dy * dy + dz * dz < r * r) return true;
	}
	return false;
}

void World::DrawDebug() const
{
	glPushAttrib(GL_ENABLE_BIT | GL_LINE_BIT | GL_CURRENT_BIT);
	glDisable(GL_LIGHTING);
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_FOG);
	glColor3f(1.0f, 0.2f, 0.2f);
	for (size_t i = 0; i < boxes.size(); i++)
	{
		const AABB& b = boxes[i];
		if (!b.on) continue;
		glBegin(GL_LINE_LOOP); glVertex3f(b.minx, b.miny, b.minz); glVertex3f(b.maxx, b.miny, b.minz); glVertex3f(b.maxx, b.miny, b.maxz); glVertex3f(b.minx, b.miny, b.maxz); glEnd();
		glBegin(GL_LINE_LOOP); glVertex3f(b.minx, b.maxy, b.minz); glVertex3f(b.maxx, b.maxy, b.minz); glVertex3f(b.maxx, b.maxy, b.maxz); glVertex3f(b.minx, b.maxy, b.maxz); glEnd();
		glBegin(GL_LINES);
			glVertex3f(b.minx, b.miny, b.minz); glVertex3f(b.minx, b.maxy, b.minz);
			glVertex3f(b.maxx, b.miny, b.minz); glVertex3f(b.maxx, b.maxy, b.minz);
			glVertex3f(b.maxx, b.miny, b.maxz); glVertex3f(b.maxx, b.maxy, b.maxz);
			glVertex3f(b.minx, b.miny, b.maxz); glVertex3f(b.minx, b.maxy, b.maxz);
		glEnd();
	}
	glPopAttrib();
}
