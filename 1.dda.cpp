#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

int main() {
    int x1, y1, x2, y2;
    cout << "Enter x1 y1 x2 y2: ";
    cin >> x1 >> y1 >> x2 >> y2;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    int dx = x2 - x1, dy = y2 - y1;
    // Direct Line Equation
    double m = dx ? (double)dy / dx : 0, b = y1 - m * x1;
    if (abs(dx) >= abs(dy))
        for (int x = min(x1, x2); x <= max(x1, x2); x++) putpixel(x, round(m * x + b), WHITE);
    else
        for (int y = min(y1, y2); y <= max(y1, y2); y++) putpixel(dx ? round((y - b) / m) : x1, y, WHITE);

    // DDA Algorithm (shifted +50 in y)
    int steps = max(abs(dx), abs(dy));
    double x = x1, y = y1, xi = steps ? (double)dx / steps : 0, yi = steps ? (double)dy / steps : 0;
    for (int i = 0; i <= steps; i++) {
        putpixel(round(x), round(y) + 50, YELLOW);
        x += xi; y += yi;
    }

    getch(); closegraph(); return 0;
}
