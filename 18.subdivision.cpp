#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

struct Poly { int x1, y1, x2, y2, z, color; };

void subdivide(int x1, int y1, int x2, int y2, vector<Poly> p) {
    if (x1 > x2 || y1 > y2) return;
    vector<Poly> pvpl;
    for (Poly a : p) {
        if (a.x2 < x1 || a.x1 > x2 || a.y2 < y1 || a.y1 > y2) continue;
        pvpl.push_back(a);
        if (a.x1 <= x1 && a.x2 >= x2 && a.y1 <= y1 && a.y2 >= y2) break;
    }
    if (pvpl.empty()) return;
    if (pvpl.size() == 1) {
        Poly a = pvpl[0];
        setfillstyle(SOLID_FILL, a.color);
        bar(max(x1, a.x1), max(y1, a.y1), min(x2, a.x2), min(y2, a.y2));
        return;
    }
    if (x1 == x2 && y1 == y2) { putpixel(x1, y1, pvpl[0].color); return; }

    int mx = (x1 + x2) / 2, my = (y1 + y2) / 2;
    subdivide(x1, y1, mx, my, pvpl); subdivide(mx + 1, y1, x2, my, pvpl);
    subdivide(x1, my + 1, mx, y2, pvpl); subdivide(mx + 1, my + 1, x2, y2, pvpl);
}

int main() {
    vector<Poly> p = {{100, 100, 350, 300, 5, RED}, {200, 150, 450, 350, 2, GREEN}, {150, 200, 400, 400, 8, BLUE}};
    sort(p.begin(), p.end(), [](Poly a, Poly b) { return a.z < b.z; });
    int gd = DETECT, gm; initgraph(&gd, &gm, (char*)"");
    setbkcolor(BLACK); cleardevice();
    subdivide(0, 0, getmaxx(), getmaxy(), p);
    getch(); closegraph(); return 0;
}
