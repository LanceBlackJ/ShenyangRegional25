#include <iostream>
#include <algorithm>

using namespace std;

typedef long long ll;

const int N = 5e5 + 5;

int a[N * 2];

int primes[N * 3], cnt;
bool st[N * 3];

void init(int n){
    for (int i = 2; i <= n; i ++) {
        if (!st[i]) primes[cnt ++] = i;
        for (int j = 0; primes[j] <= n / i; j ++){
            st[primes[j] * i] = true;
            if (i % primes[j] == 0) break;
        }
    }
}

int qmi(int a, int k, int p){
    int res = 1;
    while (k) {
        if (k & 1) res = (ll) res * a % p;
        k >>= 1;
        a = (ll) a * a % p;
    }
    return res % p;
}

int zo[N];

int main() {
    int op, n, m;
    cin >> op >> n >> m;
    init(m * 2);
    int p = 0;
    for (int i = m + 1; i < 2 * m; i ++) {
        if (!st[i]){
            p = i;
            break;
        }
    }
    if (op == 1) {
        while(n --) {
            int x;
            cin >> x;
            for (int i = 1; i <= m; i ++) cout << i << " ";
            for (int i = 1; i <= m; i ++) a[i] = i;
            for (int i = m + 1, j = 1; i <= p; i ++, j ++) a[i] = j;
            rotate(a + 1, a + 1 + x, a + p + 1);
            for (int i = 1; i <= p; i ++) cout << a[i] << " ";
            for (int i = p - m + 1; i <= m; i ++) cout << i << " ";
            cout << endl;
        }
    }else {
        while (n --) {
            for (int i = 1; i <= m; i ++) cin >> zo[i];
            int s1 = 0, s2 = 0, c = 0;
            for (int i = 1; i <= m; i ++) if (zo[i]) s1 = (s1 + i) % p, c ++;
            for (int i = m + 1, t = 1; i <= p; i ++, t ++) if (zo[t]) s1 = (s1 + i) % p, c ++;
            for (int i = 1; i <= p; i ++) {
                int x;
                cin >> x;
                if (x) s2 = (s2 + i) % p;
            }
            cout << (s1 - s2 + p) % p * qmi(c, p - 2, p) % p << endl;
            int tmp;
            for (int i = 1; i <= 2 * m - p; i++) cin >> tmp;
        }
    }
    return 0;
}