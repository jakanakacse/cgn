#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

int ox, oy;
void L(double x1, double y1, double x2, double y2) {
    line(ox + round(x1), oy - round(y1), ox + round(x2), oy - round(y2));
}
void draw(double x[], double y[], int c) {
    setcolor(c);
    for (int i = 0; i < 3; i++) L(x[i], y[i], x[(i + 1) % 3], y[(i + 1) % 3]);
}

int main() {
    double x[] = {40, 140, 90}, y[] = {40, 40, 120}, tx = 0, ty = 0, sx = 1, sy = 1, a = 0;
    int ch;
    cout << "1. Translation\n2. Rotation\n3. Scaling\nChoice: ";
    cin >> ch;
    if (ch == 1) { cout << "tx ty: "; cin >> tx >> ty; }
    else if (ch == 2) { cout << "angle: "; cin >> a; a *= M_PI / 180; }
    else if (ch == 3) { cout << "sx sy: "; cin >> sx >> sy; if (sx <= 0 || sy <= 0) return 1; }
    else return 1;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");
    ox = getmaxx() / 2; oy = getmaxy() / 2;
    setcolor(DARKGRAY); L(-300, 0, 300, 0); L(0, -300, 0, 300);
    draw(x, y, WHITE);

    double c = cos(a), s = sin(a);
    setcolor(GREEN);
    L(tx - 200 * c, ty - 200 * s, tx + 200 * c, ty + 200 * s);
    L(tx + 200 * s, ty - 200 * c, tx - 200 * s, ty + 200 * c);
    for (int i = -5; i <= 5; i++) {
        circle(ox + round(tx + i * 20 * sx * c), oy - round(ty + i * 20 * sx * s), 2);
        circle(ox + round(tx - i * 20 * sy * s), oy - round(ty + i * 20 * sy * c), 2);
    }
    outtextxy(ox + round(tx + 180 * c), oy - round(ty + 180 * s), (char*)"X'");
    outtextxy(ox + round(tx - 180 * s), oy - round(ty + 180 * c), (char*)"Y'");

    for (int i = 0; i < 3; i++) {
        double u = x[i] - tx, v = y[i] - ty;
        cout << "(" << (u * c + v * s) / sx << ", " << (-u * s + v * c) / sy << ")\n";
    }
    getch(); closegraph(); return 0;
}
