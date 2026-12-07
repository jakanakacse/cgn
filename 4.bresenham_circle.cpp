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
    int xc, yc, r;
    cout << "Enter center xc yc and radius r: ";
    cin >> xc >> yc >> r;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");
    int x = 0, y = r, d = 3 - 2 * r;
    while (x <= y) {
        plot8(xc, yc, x, y, WHITE);
        if (d < 0) d += 4 * x + 6;
        else { d += 4 * (x - y) + 10; y--; }
        x++;
    }
    getch(); closegraph(); return 0;
}
