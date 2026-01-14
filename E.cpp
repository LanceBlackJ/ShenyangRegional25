#include <iostream>
#include <cstring>
#include <algorithm>

using namespace std;

typedef long long ll;

const int N = 2e5 + 5, mod = 998244353;

int a[N], last[N], v[N], inv[N];

int qmi(int a, int k, int p){
    int res = 1;
    while (k) {
        if (k & 1) res = (ll) res * a % p;
        k >>= 1;
        a = (ll) a * a % p;
    }
    return res % p;
}

int main() {
    for (int i = 1; i < N; i ++) inv[i] = qmi(i, mod - 2, mod);
    int T;
    cin >> T;
    while (T --){
        memset(last, 0, sizeof last);
        int n, m;
        cin >> n >> m;
        for (int i = 1; i <= m; i ++) cin >> a[i];
        int tot = 0;
        for (int i = m; i; i --){
            tot ++;
            if (last[a[i]])
                tot += max(0, n + 1 - (tot - last[a[i]]));
            last[a[i]] = tot;
        }
        for (int i = 1; i <= 2 * n; i ++){
            if (!last[i]) v[i] = n + 1;
            else v[i] = min(n + 1, tot - last[i] + 1);
        }
        sort(v + 1, v + 1 + 2 * n);
        ll ans = tot;
        for (int k = 1; k <= n; k ++){
            int ps = 2 * n;
            ll nu = 1;
            for (int i = 1; i <= n; i ++){
                while (ps && v[ps] + i - 2 >= k) ps --;
                nu = nu * (1 - (ll)ps * inv[2 * n - i + 1] % mod + mod) % mod;
            }
            ans = (ans + 1 - nu + mod) % mod;
        }
        cout << ans << endl;
    }
    return 0;
}