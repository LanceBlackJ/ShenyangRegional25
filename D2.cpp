#include <iostream>
#include <algorithm>
#define x first
#define y second

using namespace std;

typedef unsigned long long ull;
typedef long long ll;
typedef pair<ll, ll> pll;

int s[10][7] = {
        {1, 1, 1, 0, 1, 1, 1},
        {0, 0, 1, 0, 0, 1, 0},
        {1, 0, 1, 1, 1, 0, 1},
        {1, 0, 1, 1, 0, 1, 1},
        {0, 1, 1, 1, 0, 1, 0},
        {1, 1, 0, 1, 0, 1, 1},
        {1, 1, 0, 1, 1, 1, 1},
        {1, 0, 1, 0, 0, 1, 0},
        {1, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 1, 0, 1, 1}
};

int getc(char c) {
    if (c == '0') return 1;
    if (c == '1') return 2;
    return 0;
}

int popcnt(int x) {
    int res = 0;
    while (x) {
        if (x & 1) res++;
        x >>= 1;
    }
    return res;
}

pll op(pll a, pll b) {
    if (a.y == 0) return b;
    if (b.y == 0) return a;
    if (a.x == b.x) return pll(a.x, a.y + b.y);
    return (a.x > b.x) ? a : b;
}

pll f[70][2], g[70][2];
int c[9][7];
ull C[70][70];
string state[7];

int main() {
    C[0][0] = 1;
    for (int i = 0; i <= 64; i++) {
        for (int j = 0; j <= i; j++) {
            C[i + 1][j] += C[i][j];
            C[i + 1][j + 1] += C[i][j];
        }
    }
    int T;
    cin >> T;
    while (T --) {
        int n, k;
        cin >> n >> k;
        for (int i = 0; i <= k; i++) f[i][0] = {0, 0}, f[i][1] = {0, 0};
        for (int i = 0; i < 7; i++) cin >> state[i];
        for (int i = 0; i < n; i++) {
            c[i][0] = getc(state[0][i * 5 + 1]);
            c[i][1] = getc(state[1][i * 5 + 0]);
            c[i][2] = getc(state[1][i * 5 + 3]);
            c[i][3] = getc(state[3][i * 5 + 1]);
            c[i][4] = getc(state[4][i * 5 + 0]);
            c[i][5] = getc(state[4][i * 5 + 3]);
            c[i][6] = getc(state[6][i * 5 + 1]);
        }
        f[0][1] = {0, 1};
        int sg = 0;
        for (int t = 0; t < n; t++) {
            int func = 0, val = 0;
            for (int i = 0; i < 7; i++) {
                if (c[t][i] == 0) func |= (1 << i);
                if (c[t][i] == 2) val |= (1 << i);
            }
            for (int i = 0; i <= k; i++) g[i][0] = pll(0, 0), g[i][1] = pll(0, 0);
            int mask = (1 << 7) - 1;
            for (int m = 0; m < (1 << 7); m ++) {
                int pc = popcnt(m);
                int mm = (m | func) ^ mask;
                int c0 = 0, c1 = 0;
                for (int v = 0; v <= 9; v++) {
                    int pat = 0;
                    for (int j = 0; j < 7; j++) if (s[v][j]) pat |= (1 << j);
                    if ((val & mm) == (pat & mm)) {
                        c0++;
                        if (v != 0) c1++;
                    }
                }
                if (t == n - 1) c1 = c0;
                int off = ((val & mm) == 0);
                if (off) {
                    if (c0 == 0) {
                        for (int i = pc; i <= k; i++) {
                            int a = 7 * t - sg;
                            int b = i - pc - sg;
                            if (b >= 0 && b <= a && C[a][b])
                                g[i][1] = op(g[i][1], pll((ull)c1, C[a][b]));
                        }
                    } else {
                        for (int i = pc; i <= k; i++) {
                            pll p = f[i - pc][1];
                            if (p.y == 0) continue;
                            p.x = p.x * c0 + c1;
                            g[i][1] = op(g[i][1], p);
                        }
                    }
                }
                if (c0 == 0) {
                    for (int i = pc; i <= k; i++) {
                        int a = 7 * t - sg;
                        int b = i - pc - sg;
                        if (b >= 0 && b <= a && C[a][b])
                            g[i][0] = op(g[i][0], {c1, C[a][b]});
                    }
                } else {
                    for (int i = pc; i <= k; i++) {
                        pll p = f[i - pc][0];
                        if (p.y) {
                            p.x = p.x * c0;
                            g[i][0] = op(g[i][0], p);
                        }
                        if (!off) {
                            pll pp = f[i - pc][1];
                            if (pp.y) {
                                pp.x = pp.x * c0 + c1;
                                g[i][0] = op(g[i][0], pp);
                            }
                        }
                    }
                }
            }
            for (int i = 0; i <= k; i++) f[i][0] = g[i][0], f[i][1] = g[i][1];
            for (int i = 0; i < 7; i ++) if (c[t][i] == 2) sg ++;
        }
        pll ans = {0, 0};
        for (int i = 0; i <= k; i++) ans = op(ans, f[i][0]);
        for (int i = 0; i <= k; i++) ans = op(ans, f[i][1]);
        if (ans.x == 0) {
            ll x = 0;
            for (int i = 0; i <= k; i++) x += C[7 * n][i];
            ans.y = x;
        }
        cout << ans.x << " " << ans.y << endl;
    }
    return 0;
}