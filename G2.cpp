#include <iostream>
#include <cmath>
#define x first
#define y second

using namespace std;

const int N = 1005;

typedef pair<double, double> pdd;

pdd p[N], q[N], mink[N * 2], pt[N], qt[N], ea[N], eb[N], merged[N * 2];

double cross(pdd p1, pdd p2) {
    return p1.x * p2.y - p1.y * p2.x;
}

double area(pdd a, pdd b, pdd c) {
    return 0.5 * fabs(cross({b.x - a.x, b.y - a.y}, {c.x - a.x, c.y - a.y}));
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        for (int i = 1; i <= n; i++) cin >> p[i].x >> p[i].y;
        for (int i = 1; i <= m; i++) cin >> q[i].x >> q[i].y;
        double P = 0, Q = 0;
        for (int i = 3; i <= n; i++) P += area(p[1], p[i-1], p[i]);
        for (int i = 3; i <= m; i++) Q += area(q[1], q[i-1], q[i]);
        for (int i = 1; i <= m; i++) {
            q[i].x = -q[i].x;
            q[i].y = -q[i].y;
        }
        int p_min = 1;
        for (int i = 2; i <= n; i++) {
            if (p[i].y < p[p_min].y || (p[i].y == p[p_min].y && p[i].x < p[p_min].x))
                p_min = i;
        }
        int q_min = 1;
        for (int i = 2; i <= m; i++) {
            if (q[i].y < q[q_min].y || (q[i].y == q[q_min].y && q[i].x < q[q_min].x))
                q_min = i;
        }
        for (int i = 1; i <= n; i++) pt[i] = p[(p_min + i - 2) % n + 1];
        for (int i = 1; i <= m; i++) qt[i] = q[(q_min + i - 2) % m + 1];
        for (int i = 1; i <= n; i++)
            ea[i] = {pt[i % n + 1].x - pt[i].x, pt[i % n + 1].y - pt[i].y};
        for (int i = 1; i <= m; i++)
            eb[i] = {qt[i % m + 1].x - qt[i].x, qt[i % m + 1].y - qt[i].y};
        int i = 1, j = 1, k = 1;
        while (i <= n && j <= m) {
            if (cross(ea[i], eb[j]) > 0) merged[k++] = ea[i++];
            else merged[k++] = eb[j++];
        }
        while (i <= n) merged[k++] = ea[i++];
        while (j <= m) merged[k++] = eb[j++];
        mink[1] = {pt[1].x + qt[1].x, pt[1].y + qt[1].y};
        for (i = 2; i <= n + m; i++)
            mink[i] = {mink[i-1].x + merged[i-1].x, mink[i-1].y + merged[i-1].y};
        double D = 0;
        for (i = 3; i <= n + m; i++)
            D += area(mink[1], mink[i-1], mink[i]);
        double ans = P * Q / D;
        printf("%.10f\n", ans);
    }
    return 0;
}