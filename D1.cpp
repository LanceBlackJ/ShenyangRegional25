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
        res += x & 1;
        x >>= 1;
    }
    return res;
}

pll op(pll a, pll b) {
    if (a.y == 0) return b;
    if (b.y == 0) return a;
    if (a.x == b.x) return {a.x, a.y + b.y};
    return a.x > b.x ? a : b;
}

pll f[70][70][2];
int c[70][7];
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
    while (T--) {
        int n, k;
        cin >> n >> k;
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
        for (int i = 0; i <= n; i ++)
            for (int j = 0; j <= k; j ++)
                f[i][j][0] = f[i][j][1] = {0, 0};
        f[0][0][1] = {0, 1};
        int sg = 0;
        for (int i = 0; i < n; i++) {
            int func = 0, val = 0;
            for (int j = 0; j < 7; j ++) {
                if (c[i][j] == 0) func |= (1 << j);
                if (c[i][j] == 2) val |= (1 << j);
            }
            int mask = (1 << 7) - 1;
            for (int m = 0; m < (1 << 7); m ++) {
                int pc = popcnt(m);
                int mm = (m | func) ^ mask;
                int c0 = 0, c1 = 0;
                for (int v = 0; v <= 9; v ++) {
                    int pat = 0;
                    for (int j = 0; j < 7; j ++) if (s[v][j]) pat |= (1 << j);
                    if ((val & mm) == (pat & mm)) {
                        c0 ++;
                        if (v != 0) c1 ++;
                    }
                }
                if (i == n - 1) c1 = c0;
                int off = ((val & mm) == 0);
                if (off) {
                    if (c0 == 0) {
                        for (int j = pc; j <= k; j ++) {
                            int a = 7 * i - sg;
                            int b = j - pc - sg;
                            if (b >= 0 && b <= a && C[a][b])
                                f[i + 1][j][1] = op(f[i + 1][j][1], {c1, C[a][b]});
                        }
                    } else {
                        for (int j = pc; j <= k; j ++) {
                            pll p = f[i][j - pc][1];
                            if (p.y == 0) continue;
                            p.x = p.x * c0 + c1;
                            f[i + 1][j][1] = op(f[i + 1][j][1], p);
                        }
                    }
                }
                if (c0 == 0) {
                    for (int j = pc; j <= k; j ++) {
                        int a = 7 * i - sg;
                        int b = j - pc - sg;
                        if (b >= 0 && b <= a && C[a][b])
                            f[i + 1][j][0] = op(f[i + 1][j][0], {c1, C[a][b]});
                    }
                } else {
                    for (int j = pc; j <= k; j++) {
                        pll p0 = f[i][j - pc][0];
                        if (p0.y) {
                            p0.x = p0.x * c0;
                            f[i + 1][j][0] = op(f[i + 1][j][0], p0);
                        }
                        if (!off) {
                            pll p1 = f[i][j - pc][1];
                            if (p1.y) {
                                p1.x = p1.x * c0 + c1;
                                f[i + 1][j][0] = op(f[i + 1][j][0], p1);
                            }
                        }
                    }
                }
            }
            for (int j = 0; j < 7; j ++) if (c[i][j] == 2) sg ++;
        }
        pll ans = {0, 0};
        for (int i = 0; i <= k; i ++) {
            ans = op(ans, f[n][i][0]);
            ans = op(ans, f[n][i][1]);
        }
        if (ans.x == 0) {
            ull t = 0;
            for (int i = 0; i <= k; i++) t += C[7 * n][i];
            ans.y = t;
        }
        cout << ans.x << " " << ans.y << endl;
    }
    return 0;
}