#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

long long nCr(int n, int k) {
    long long v = 1;
    for (int i = 1; i <= k; i++) v = v * (n - i + 1) / i;
    return v;
}

int main() {
    int n; cout << "Control points (>=2): "; cin >> n; if (n < 2) return 1;
    vector<double> x(n), y(n); cout << "Enter (x y):\n";
    for (int i = 0; i < n; i++) cin >> x[i] >> y[i];

    int gd = DETECT, gm; initgraph(&gd, &gm, (char*)"");
    setcolor(YELLOW);
    for (int i = 0; i < n; i++) {
        circle(round(x[i]), round(y[i]), 3);
        if (i) line(round(x[i - 1]), round(y[i - 1]), round(x[i]), round(y[i]));
    }
    for (double t = 0; t <= 1.0001; t += 0.001) {
        double px = 0, py = 0;
        for (int i = 0; i < n; i++) {
            double b = nCr(n - 1, i) * pow(t, i) * pow(1 - t, n - 1 - i);
            px += b * x[i]; py += b * y[i];
        }
        putpixel(round(px), round(py), WHITE);
    }
    getch(); closegraph(); return 0;
}
