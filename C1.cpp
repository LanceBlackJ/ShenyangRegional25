#include <iostream>
#include <cstring>
#include <algorithm>

using namespace std;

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

int nxt[N * 2];
int S[N * 4], P[N * 4];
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
            for (int i = 1; i <= m; i ++) S[i] = zo[i];
            for (int i = m + 1, t = 1; i <= p; i ++, t ++) S[i] = zo[t];
            memcpy(S + 1 + p, S + 1, p * sizeof(int));
            for (int i = 1; i <= p; i ++) cin >> P[i];
            for (int i = 2, j = 0; i <= p; i ++){
                while (j && P[i] != P[j + 1]) j = nxt[j];
                if (P[i] == P[j + 1]) j ++;
                nxt[i] = j;
            }
            int k = 0;
            for (int i = 1, j = 0; i <= p * 2; i ++){
                while (j && S[i] != P[j + 1]) j = nxt[j];
                if (S[i] == P[j + 1]) j ++;
                if (j == p) {
                    k = i - j;
                    break;
                }
            }
            cout << k << endl;
            int tmp;
            for (int i = 1; i <= 2 * m - p; i++) cin >> tmp;
        }
    }
    return 0;
}