// Andrew
#include <iostream>
#include <algorithm>
#include <cmath>
#include <cstring>
#define x first
#define y second

using namespace std;

typedef pair<double, double> pdd;

const int N = 1005;

int tot;
pdd p[N], q[N], r[N * N], h[N * N];
int stk[N * N];
bool used[N * N];

pdd operator-(pdd a, pdd b) {
    return { a.x - b.x,a.y - b.y };
}

double cross(pdd a, pdd b) {
    return a.x * b.y - b.x * a.y;
}

double area(pdd a, pdd b, pdd c) {
    return 0.5 * cross(b - a, c - a);
}

double Andrew() {
    int tp = 0;
    sort(r + 1, r + 1 + tot);
    stk[++tp] = 1;
    for (int i = 2; i <= tot; ++i) {
        while (tp >= 2 && cross(r[stk[tp]] - r[stk[tp - 1]], r[i] - r[stk[tp]]) <= 0)
            used[stk[tp--]] = false;
        used[i] = true;
        stk[++tp] = i;
    }
    int tmp = tp;
    for (int i = tot - 1; i > 0; --i)
        if (!used[i]) {
            while (tp > tmp && cross(r[stk[tp]] - r[stk[tp - 1]], r[i] - r[stk[tp]]) <= 0)
                used[stk[tp--]] = false;
            used[i] = true;
            stk[++tp] = i;
        }
    for (int i = 1; i <= tp; ++i) h[i] = r[stk[i]];
    int cnt = tp - 1;
    double res = 0;
    for (int i = 2; i <= cnt; i ++)
        res += fabs(area(h[1], h[i], h[i + 1]));
    return res;
}

int main() {
    int T;
    cin >> T;
    while (T --){
        memset(used, 0, sizeof used);
        int n, m;
        cin >> n >> m;
        tot = n * m;
        for (int i = 1; i <= n; i ++) cin >> p[i].x >> p[i].y;
        for (int i = 1; i <= m; i ++) cin >> q[i].x >> q[i].y;
        double P = 0, Q = 0;
        for (int i = 2; i < n; i ++) P += area(p[1], p[i], p[i + 1]);
        for (int i = 2; i < m; i ++) Q += area(q[1], q[i], q[i + 1]);
        for (int i = 1, t = 1; i <= n; i ++)
            for (int j = 1; j <= m; j ++)
                r[t ++] = p[i] - q[j];
        double D = Andrew();
        double ans = P * Q / D;
        printf("%.10f\n", ans);
    }
    return 0;
}