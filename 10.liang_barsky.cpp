#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

int main() {
    double x1, y1, x2, y2, xmin, ymin, xmax, ymax;
    cout << "Enter x1 y1 x2 y2: "; cin >> x1 >> y1 >> x2 >> y2;
    cout << "Enter xmin ymin xmax ymax: "; cin >> xmin >> ymin >> xmax >> ymax;
    double dx = x2 - x1, dy = y2 - y1, u1 = 0, u2 = 1;
    double p[] = {-dx, dx, -dy, dy}, q[] = {x1 - xmin, xmax - x1, y1 - ymin, ymax - y1};
    bool accept = true;
    for (int i = 0; i < 4; i++) {
        if (p[i] == 0 && q[i] < 0) { accept = false; break; }
        if (p[i] < 0) u1 = max(u1, q[i] / p[i]);
        else if (p[i] > 0) u2 = min(u2, q[i] / p[i]);
    }
    if (u1 > u2) accept = false;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");
    setcolor(WHITE); rectangle(xmin, ymin, xmax, ymax);
    setcolor(RED); line(x1, y1, x2, y2);
    if (accept) { setcolor(GREEN); line(x1 + u1 * dx, y1 + u1 * dy, x1 + u2 * dx, y1 + u2 * dy); }
    else outtextxy(20, 20, (char*)"Line is outside");
    getch(); closegraph(); return 0;
}
