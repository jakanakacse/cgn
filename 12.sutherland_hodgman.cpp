#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

struct Point { double x, y; };
void drawPoly(vector<Point> p, int c) {
    setcolor(c);
    for (int i = 0; i < (int)p.size(); i++)
        line(round(p[i].x), round(p[i].y), round(p[(i + 1) % p.size()].x), round(p[(i + 1) % p.size()].y));
}
bool inside(Point p, int edge, double b) {
    if (edge == 0) return p.x >= b;
    if (edge == 1) return p.x <= b;
    if (edge == 2) return p.y >= b;
    return p.y <= b;
}
Point intersect(Point a, Point b, int edge, double bound) {
    double t = (edge < 2) ? (bound - a.x) / (b.x - a.x) : (bound - a.y) / (b.y - a.y);
    return {a.x + t * (b.x - a.x), a.y + t * (b.y - a.y)};
}
vector<Point> clipEdge(vector<Point> in, int edge, double bound) {
    vector<Point> out; if (in.empty()) return out;
    Point prev = in.back();
    for (Point cur : in) {
        if (inside(cur, edge, bound)) {
            if (!inside(prev, edge, bound)) out.push_back(intersect(prev, cur, edge, bound));
            out.push_back(cur);
        } else if (inside(prev, edge, bound)) out.push_back(intersect(prev, cur, edge, bound));
        prev = cur;
    }
    return out;
}

int main() {
    int n; cout << "Vertices: "; cin >> n; if (n < 3) return 1;
    vector<Point> subj(n); cout << "Enter (x y):\n";
    for (int i = 0; i < n; i++) cin >> subj[i].x >> subj[i].y;
    double xmin, ymin, xmax, ymax; cout << "Window xmin ymin xmax ymax: "; cin >> xmin >> ymin >> xmax >> ymax;

    vector<Point> q = clipEdge(clipEdge(clipEdge(clipEdge(subj, 0, xmin), 1, xmax), 2, ymin), 3, ymax);
    int gd = DETECT, gm; initgraph(&gd, &gm, (char*)"");
    setcolor(WHITE); rectangle(xmin, ymin, xmax, ymax);
    drawPoly(subj, LIGHTGRAY); drawPoly(q, GREEN);
    getch(); closegraph(); return 0;
}
