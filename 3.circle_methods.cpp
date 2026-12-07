#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

void plot8(int xc, int yc, int x, int y, int c) {
    putpixel(xc + x, yc + y, c); putpixel(xc - x, yc + y, c);
    putpixel(xc + x, yc - y, c); putpixel(xc - x, yc - y, c);
    putpixel(xc + y, yc + x, c); putpixel(xc - y, yc + x, c);
    putpixel(xc + y, yc - x, c); putpixel(xc - y, yc - x, c);
}

int main() {
    int r;
    cout << "Enter radius (max ~100): ";
    cin >> r;
    if (r <= 0) return 1;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");
    int cy = getmaxy() / 2, cx[] = {getmaxx() / 4, getmaxx() / 2, 3 * getmaxx() / 4};
    outtextxy(cx[0] - 45, 20, (char*)"Symmetric point");
    outtextxy(cx[1] - 45, 20, (char*)"Second-order");
    outtextxy(cx[2] - 45, 20, (char*)"Trigonometric");

    for (int x = 0; x <= r; x++) {
        int y = round(sqrt((double)r * r - x * x));
        if (x > y) break;
        plot8(cx[0], cy, x, y, WHITE);
    }
    for (int x = 0; x <= r; x++)
        plot8(cx[1], cy, x, round(sqrt((double)r * r - x * x)), GREEN);
    for (double a = 0; a <= M_PI / 4; a += 1.0 / r)
        plot8(cx[2], cy, round(r * cos(a)), round(r * sin(a)), YELLOW);

    getch(); closegraph(); return 0;
}
