#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

int ox, oy;
void L(double x1, double y1, double x2, double y2) {
    line(ox + round(x1), oy - round(y1), ox + round(x2), oy - round(y2));
}
void draw(double x[], double y[], double hx, double hy, int c) {
    setcolor(c);
    double X[3], Y[3];
    for (int i = 0; i < 3; i++) { X[i] = x[i] + hx * y[i]; Y[i] = y[i] + hy * x[i]; }
    for (int i = 0; i < 3; i++) L(X[i], Y[i], X[(i + 1) % 3], Y[(i + 1) % 3]);
}

int main() {
    double x[] = {20, 100, 60}, y[] = {20, 20, 90}, hx, hy;
    cout << "Enter hx hy: ";
    cin >> hx >> hy;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");
    ox = getmaxx() / 2; oy = getmaxy() / 2;
    setcolor(DARKGRAY); L(-300, 0, 300, 0); L(0, -300, 0, 300);

    draw(x, y, 0, 0, WHITE);
    draw(x, y, hx, 0, GREEN);
    draw(x, y, 0, hy, CYAN);
    draw(x, y, hx, hy, YELLOW);
    getch(); closegraph(); return 0;
}
