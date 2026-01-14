#include <iostream>
#include <cstring>

using namespace std;

const int N = 305;

int n, m, x, y;
bool c[N][N];
int stk[N], tp, pos[N];
bool vis[N], bk[N];

bool dfs(int u) {
    stk[++ tp] = u;
    vis[u] = bk[u] = true;
    for (int v = 1; v <= n; v++) {
        if (!c[u][v]) continue;
        if (tp >= 2 && v == stk[tp - 1]) continue;
        if (bk[v] && vis[v]) return true;
    }
    for (int v = 1; v <= n; v++) {
        if (!c[u][v]) continue;
        if (!bk[v] && dfs(v)) return true;
    }
    tp --;
    vis[u] = false;
    return false;
}

int main() {
    int T;
    cin >> T;
    while (T --) {
        cin >> n >> m >> x >> y;
        memset(c, 0, sizeof c);
        memset(vis, 0, sizeof vis);
        memset(bk, 0, sizeof bk);
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            c[u][v] = c[v][u] = true;
        }
        if (!c[x][y]) {
            cout << "Yes" << endl;
            for (int i = 1; i <= n; i++) {
                for (int j = i + 1; j <= n; j++) {
                    if (!c[i][j]) continue;
                    if (i == x || i == y) cout << j << " " << i << endl;
                    else cout << i << " " << j << endl;
                }
            }
            continue;
        }
        tp = 1;
        stk[1] = x;
        vis[x] = bk[x] = true;
        if (!dfs(y)) {
            memset(vis, 0, sizeof vis);
            memset(bk, 0, sizeof bk);
            tp = 1;
            stk[1] = y;
            vis[y] = bk[y] = true;
            if (!dfs(x)) {
                cout << "No" << endl;
                continue;
            }
        }
        cout << "Yes" << endl;
        int a = tp - 1, b = tp - 1;
        for (int i = 1; i <= tp; i++) pos[stk[i]] = i;
        int p = stk[tp];
        for (int v = 1; v <= n; v++) {
            if (!c[p][v]) continue;
            if (tp >= 2 && v == stk[tp - 1]) continue;
            if (vis[v]) {
                if (pos[v] < a) b = a, a = pos[v];
                else if (pos[v] < b) b = pos[v];
            }
        }
        while (tp > b) tp --;
        stk[++ tp] = p;
        pos[p] = tp;
        memset(vis, 0, sizeof vis);
        for (int i = 1; i <= tp; i++) vis[stk[i]] = true;
        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (!c[i][j]) continue;
                if (vis[i] && vis[j]) {
                    if (pos[i] + 1 == pos[j]) cout << i << " " << j << endl;
                    else if (pos[j] + 1 == pos[i]) cout << j << " " << i << endl;
                    else if (pos[i] < pos[j]) cout << j << " " << i << endl;
                    else cout << i << " " << j << endl;
                } else if (vis[i]) cout << j << " " << i << endl;
                else cout << i << " " << j << endl;
            }
        }
    }
    return 0;
}