#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

void proj(double x, double y, double &sx, double &sy) {
    double z = (x * x + y * y) / 180.0;
    sx = 320 + (x - y) * 0.75;
    sy = 100 + (x + y) * 0.35 + z;
}

int main() {
    int gd = DETECT, gm; initgraph(&gd, &gm, (char*)"");
    double x1, y1, x2, y2;
    setcolor(CYAN);
    for (int x = -100; x <= 100; x += 10) for (int y = -100; y < 100; y += 2) {
        proj(x, y, x1, y1); proj(x, y + 2, x2, y2);
        line(round(x1), round(y1), round(x2), round(y2));
    }
    setcolor(YELLOW);
    for (int y = -100; y <= 100; y += 10) for (int x = -100; x < 100; x += 2) {
        proj(x, y, x1, y1); proj(x + 2, y, x2, y2);
        line(round(x1), round(y1), round(x2), round(y2));
    }
    getch(); closegraph(); return 0;
}
