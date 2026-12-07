#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

struct Point { double x, y; };
struct Node { Point p; bool inter, enter, vis; int link; };
struct Hit { double t; int id; Point p; bool enter; };

void drawPoly(vector<Point> p, int c) {
    setcolor(c);
    for (int i = 0; i < (int)p.size(); i++)
        line(round(p[i].x), round(p[i].y), round(p[(i + 1) % p.size()].x), round(p[(i + 1) % p.size()].y));
}
double area(vector<Point> p) {
    double s = 0;
    for (int i = 0; i < (int)p.size(); i++) s += p[i].x * p[(i + 1) % p.size()].y - p[(i + 1) % p.size()].x * p[i].y;
    return s / 2;
}
bool inside(Point p, vector<Point> poly) {
    bool in = false;
    for (int i = 0, j = poly.size() - 1; i < (int)poly.size(); j = i++)
        if (((poly[i].y > p.y) != (poly[j].y > p.y)) && p.x < (poly[j].x - poly[i].x) * (p.y - poly[i].y) / (poly[j].y - poly[i].y) + poly[i].x) in = !in;
    return in;
}

int main() {
    int n; cout << "Vertices: "; cin >> n; if (n < 3) return 1;
    vector<Point> subj(n); cout << "Enter (x y):\n";
    for (int i = 0; i < n; i++) cin >> subj[i].x >> subj[i].y;
    double xmin, ymin, xmax, ymax; cout << "Window xmin ymin xmax ymax: "; cin >> xmin >> ymin >> xmax >> ymax;
    vector<Point> clip = {{xmin, ymin}, {xmax, ymin}, {xmax, ymax}, {xmin, ymax}};
    if (area(subj) < 0) reverse(subj.begin(), subj.end());

    vector<vector<Hit>> sh(n), ch(4);
    int hits = 0;
    for (int i = 0; i < n; i++) for (int j = 0; j < 4; j++) {
        Point a = subj[i], b = subj[(i + 1) % n], q = clip[j], r = clip[(j + 1) % 4];
        double den = (b.x - a.x) * (r.y - q.y) - (b.y - a.y) * (r.x - q.x);
        if (fabs(den) < 1e-9) continue;
        double t = ((q.x - a.x) * (r.y - q.y) - (q.y - a.y) * (r.x - q.x)) / den;
        double u = ((q.x - a.x) * (b.y - a.y) - (q.y - a.y) * (b.x - a.x)) / den;
        if (t <= 1e-9 || t >= 1 - 1e-9 || u <= 1e-9 || u >= 1 - 1e-9) continue;
        Point p = {a.x + t * (b.x - a.x), a.y + t * (b.y - a.y)};
        sh[i].push_back({t, hits, p, den < 0});
        ch[j].push_back({u, hits, p, den < 0});
        hits++;
    }

    vector<Node> s, c; vector<int> sp(hits), cp(hits);
    for (int i = 0; i < n; i++) {
        s.push_back({subj[i], false, false, false, -1});
        sort(sh[i].begin(), sh[i].end(), [](Hit a, Hit b) { return a.t < b.t; });
        for (Hit h : sh[i]) { sp[h.id] = s.size(); s.push_back({h.p, true, h.enter, false, -1}); }
    }
    for (int j = 0; j < 4; j++) {
        c.push_back({clip[j], false, false, false, -1});
        sort(ch[j].begin(), ch[j].end(), [](Hit a, Hit b) { return a.t < b.t; });
        for (Hit h : ch[j]) { cp[h.id] = c.size(); c.push_back({h.p, true, h.enter, false, -1}); }
    }
    for (int id = 0; id < hits; id++) { s[sp[id]].link = cp[id]; c[cp[id]].link = sp[id]; }

    vector<vector<Point>> res;
    if (!hits) {
        if (inside(subj[0], clip)) res.push_back(subj);
        else if (inside(clip[0], subj)) res.push_back(clip);
    } else for (int st = 0; st < (int)s.size(); st++) {
        if (!s[st].inter || !s[st].enter || s[st].vis) continue;
        vector<Point> poly; int idx = st; bool onS = true;
        while (poly.size() <= s.size() + c.size()) {
            if (onS) {
                if (idx == st && !poly.empty()) break;
                s[idx].vis = true; poly.push_back(s[idx].p);
                if (s[idx].inter && !s[idx].enter) { idx = (s[idx].link + 1) % c.size(); onS = false; }
                else idx = (idx + 1) % s.size();
            } else {
                if (c[idx].inter && c[idx].enter) { idx = c[idx].link; onS = true; }
                else { poly.push_back(c[idx].p); idx = (idx + 1) % c.size(); }
            }
        }
        if (poly.size() >= 3) res.push_back(poly);
    }

    int gd = DETECT, gm; initgraph(&gd, &gm, (char*)"");
    drawPoly(clip, WHITE); drawPoly(subj, LIGHTGRAY);
    for (vector<Point> poly : res) drawPoly(poly, GREEN);
    if (res.empty()) outtextxy(20, 20, (char*)"No clipped polygon");
    getch(); closegraph(); return 0;
}
