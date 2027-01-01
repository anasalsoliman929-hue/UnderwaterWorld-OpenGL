#include "Common.h"
#include "Model.h"

bool ObjModel::Load(const char* file, float scale)
{
	FILE* f = fopen(file, "r");
	if (!f) return false;

	std::vector<float> v, vt, vn;
	struct Face { std::vector<int> a, b, c; };
	std::vector<Face> faces;
	char line[512];
	while (fgets(line, sizeof(line), f))
	{
		float x, y, z;
		if (line[0] == 'v' && line[1] == ' ')       { if (sscanf(line + 2, "%f %f %f", &x, &y, &z) == 3) { v.push_back(x * scale); v.push_back(y * scale); v.push_back(z * scale); } }
		else if (line[0] == 'v' && line[1] == 't')  { if (sscanf(line + 3, "%f %f", &x, &y) == 2) { vt.push_back(x); vt.push_back(y); } }
		else if (line[0] == 'v' && line[1] == 'n')  { if (sscanf(line + 3, "%f %f %f", &x, &y, &z) == 3) { vn.push_back(x); vn.push_back(y); vn.push_back(z); } }
		else if (line[0] == 'f' && line[1] == ' ')
		{
			Face fc;
			char* p = line + 2;
			while (*p)
			{
				while (*p == ' ' || *p == '\t') p++;
				if (*p == '\n' || *p == '\r' || *p == 0) break;
				int vi = 0, ti = 0, ni = 0, n = 0;
				if (sscanf(p, "%d/%d/%d%n", &vi, &ti, &ni, &n) != 3)
				{
					ti = ni = 0;
					if (sscanf(p, "%d//%d%n", &vi, &ni, &n) != 2)
					{
						ni = 0;
						if (sscanf(p, "%d/%d%n", &vi, &ti, &n) != 2) { ti = 0; if (sscanf(p, "%d%n", &vi, &n) != 1) break; }
					}
				}
				fc.a.push_back(vi); fc.b.push_back(ti); fc.c.push_back(ni);
				p += n;
			}
			if (fc.a.size() >= 3) faces.push_back(fc);
		}
	}
	fclose(f);
	if (v.empty() || faces.empty()) return false;

	bounds = AABB(1e9f, 1e9f, 1e9f, -1e9f, -1e9f, -1e9f);
	for (size_t i = 0; i + 2 < v.size(); i += 3)
	{
		float px = v[i], py = v[i + 1], pz = v[i + 2];
		if (px < bounds.minx) bounds.minx = px;
		if (px > bounds.maxx) bounds.maxx = px;
		if (py < bounds.miny) bounds.miny = py;
		if (py > bounds.maxy) bounds.maxy = py;
		if (pz < bounds.minz) bounds.minz = pz;
		if (pz > bounds.maxz) bounds.maxz = pz;
	}

	int nv = (int)v.size() / 3, nt = (int)vt.size() / 2, nn = (int)vn.size() / 3;
	list.Begin();
	glBegin(GL_TRIANGLES);
	for (size_t k = 0; k < faces.size(); k++)
	{
		const Face& fc = faces[k];
		int n = (int)fc.a.size();
		for (int t = 1; t + 1 < n; t++)                         // تقسيم المضلع إلى مثلثات (مروحة)
		{
			int idx[3] = {0, t, t + 1};
			// Normal المسطح إن لم تتوفر Normals في الملف
			int i0 = fc.a[0] < 0 ? nv + fc.a[0] : fc.a[0] - 1, i1 = fc.a[t] < 0 ? nv + fc.a[t] : fc.a[t] - 1, i2 = fc.a[t + 1] < 0 ? nv + fc.a[t + 1] : fc.a[t + 1] - 1;
			if (i0 < 0 || i1 < 0 || i2 < 0 || i0 >= nv || i1 >= nv || i2 >= nv) continue;
			float ux = v[i1*3] - v[i0*3], uy = v[i1*3+1] - v[i0*3+1], uz = v[i1*3+2] - v[i0*3+2];
			float wx = v[i2*3] - v[i0*3], wy = v[i2*3+1] - v[i0*3+1], wz = v[i2*3+2] - v[i0*3+2];
			float fnx = uy * wz - uz * wy, fny = uz * wx - ux * wz, fnz = ux * wy - uy * wx;
			for (int c = 0; c < 3; c++)
			{
				int q = idx[c];
				int vi = fc.a[q] < 0 ? nv + fc.a[q] : fc.a[q] - 1;
				int ti = fc.b[q] < 0 ? nt + fc.b[q] : fc.b[q] - 1;
				int ni = fc.c[q] < 0 ? nn + fc.c[q] : fc.c[q] - 1;
				if (fc.c[q] != 0 && ni >= 0 && ni < nn) glNormal3f(vn[ni*3], vn[ni*3+1], vn[ni*3+2]); else glNormal3f(fnx, fny, fnz);
				if (fc.b[q] != 0 && ti >= 0 && ti < nt) glTexCoord2f(vt[ti*2], vt[ti*2+1]);
				glVertex3f(v[vi*3], v[vi*3+1], v[vi*3+2]);
			}
		}
	}
	glEnd();
	list.End();
	return true;
}
