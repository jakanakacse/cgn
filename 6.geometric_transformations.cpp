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
    double x[] = {40, 140, 90}, y[] = {40, 40, 120}, X[3], Y[3], a, b;
    int ch;
    cout << "1. Translation\n2. Rotation\n3. Scaling\nChoice: ";
    cin >> ch;
    if (ch == 1) { cout << "tx ty: "; cin >> a >> b; }
    else if (ch == 2) { cout << "angle: "; cin >> a; a *= M_PI / 180; }
    else if (ch == 3) { cout << "sx sy: "; cin >> a >> b; }
    else return 1;

    for (int i = 0; i < 3; i++) {
        if (ch == 1)      { X[i] = x[i] + a; Y[i] = y[i] + b; }
        else if (ch == 2) { X[i] = x[i] * cos(a) - y[i] * sin(a); Y[i] = x[i] * sin(a) + y[i] * cos(a); }
        else              { X[i] = x[i] * a; Y[i] = y[i] * b; }
    }

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");
    ox = getmaxx() / 2; oy = getmaxy() / 2;
    setcolor(DARKGRAY); L(-300, 0, 300, 0); L(0, -300, 0, 300);
    draw(x, y, WHITE);
    draw(X, Y, GREEN);
    getch(); closegraph(); return 0;
}
