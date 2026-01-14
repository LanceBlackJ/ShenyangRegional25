#include <iostream>

using namespace std;

typedef long long ll;

const int N = 1e6 + 5, mod = 998244353;

int a[N];
int d[N * 2];
int fact[N * 2], infact[N * 2];
int ans = 1;

int qmi(int a, int k, int p){
    int res = 1;
    while (k){
        if (k & 1) res = (ll) res * a % p;
        k >>= 1;
        a = (ll) a * a % p;
    }
    return res % p;
}

int C(int n, int m) {
    if (m == -1) return 1;
    return (ll) fact[n] * infact[m] % mod * infact[n - m] % mod;
}

int IC(int n, int m) {
    if (m == -1) return 1;
    return (ll) infact[n] * fact[m] % mod * fact[n - m] % mod;
}

void update(int i, int x) {
    ans = (ll) ans * IC(d[i - 1] + d[i] + 1, d[i]) % mod;
    ans = (ll) ans * IC(d[i] + d[i + 1] + 1, d[i + 1]) % mod;
    d[i] += x;
    ans = (ll) ans * C(d[i - 1] + d[i] + 1, d[i]) % mod;
    ans = (ll) ans * C(d[i] + d[i + 1] + 1, d[i + 1]) % mod;
}

int main() {
    fact[0] = fact[1] = 1;
    infact[0] = infact[1] = 1;
    for (int i = 2; i < N; i ++) {
        fact[i] = (ll) fact[i - 1] * i % mod;
        infact[i] = (ll) infact[i - 1] * qmi(i, mod - 2, mod) % mod;
    }
    int n;
    cin >> n;
    for (int i = 1; i <= n; i ++) cin >> a[i];
    for (int i = 1; i <= n; i ++) {
        update(i, -1), update(i + a[i], 1);
        cout << ans << " ";
    }
    return 0;
}