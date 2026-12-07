#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

struct Poly { int x[3], y[3]; double z[3]; int color; };
struct Edge { double x, dx; int ymin, ymax, id; };

double depth(Poly P, int x, int y) {
    double A = (P.x[1] - P.x[0]) * (P.y[2] - P.y[0]) - (P.y[1] - P.y[0]) * (P.x[2] - P.x[0]);
    if (fabs(A) < 1e-9) return 1e9;
    double u = ((P.x[1] - x) * (P.y[2] - y) - (P.y[1] - y) * (P.x[2] - x)) / A;
    double v = ((P.x[2] - x) * (P.y[0] - y) - (P.y[2] - y) * (P.x[0] - x)) / A;
    return u * P.z[0] + v * P.z[1] + (1 - u - v) * P.z[2];
}

int main() {
    Poly p[] = {
        {{120, 500, 300}, {100, 120, 400}, {2, 8, 5}, RED},
        {{150, 480, 320}, {350, 330, 80},  {9, 3, 6}, GREEN},
        {{200, 450, 330}, {150, 200, 380}, {7, 7, 7}, BLUE}
    };
    vector<Edge> edges, active;
    for (int k = 0; k < 3; k++) for (int i = 0; i < 3; i++) {
        int j = (i + 1) % 3, x1 = p[k].x[i], y1 = p[k].y[i], x2 = p[k].x[j], y2 = p[k].y[j];
        if (y1 == y2) continue;
        if (y1 > y2) { swap(x1, x2); swap(y1, y2); }
        edges.push_back({(double)x1, double(x2 - x1) / (y2 - y1), y1, y2, k});
    }

    int gd = DETECT, gm; initgraph(&gd, &gm, (char*)"");
    for (int y = 0; y <= getmaxy(); y++) {
        for (Edge e : edges) if (e.ymin == y) active.push_back(e);
        active.erase(remove_if(active.begin(), active.end(), [y](Edge e) { return y >= e.ymax; }), active.end());
        sort(active.begin(), active.end(), [](Edge a, Edge b) { return a.x < b.x; });

        bool in[3] = {};
        for (int i = 0; i + 1 < (int)active.size(); i++) {
            in[active[i].id] = !in[active[i].id];
            int L = max(0, (int)ceil(active[i].x)), R = min(getmaxx(), (int)ceil(active[i + 1].x) - 1);
            for (int x = L; x <= R; x++) {
                double zmin = 1e9; int color = BLACK;
                for (int j = 0; j < 3; j++) if (in[j] && depth(p[j], x, y) < zmin) {
                    zmin = depth(p[j], x, y); color = p[j].color;
                }
                putpixel(x, y, color);
            }
        }
        for (int i = 0; i < (int)active.size(); i++) active[i].x += active[i].dx;
    }
    getch(); closegraph(); return 0;
}
