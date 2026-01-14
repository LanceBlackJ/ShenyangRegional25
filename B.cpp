#include <iostream>
#include <algorithm>

using namespace std;

typedef long long ll;

const int N = 505;

int cnt[N * N];

int main() {
    int T;
    cin >> T;
    while (T--) {
        // memset(cnt, 0, sizeof cnt);
        int n, m, a, b;
        cin >> n >> m >> a >> b;
        for (int i = 0; i <= n * m + 1; i ++) cnt[i] = 0;
        for (int i = 1; i <= n * m; i ++) {
            int x;
            cin >> x;
            cnt[x] ++;
        }
        sort(cnt + 1, cnt + n * m + 1, greater<int>());
        int zero = cnt[0];
        int k = 0;
        while (cnt[k + 1] > 0) k ++;
        ll ans = (ll)a * (n * m - zero);
        ll tot = 0;
        ll lyr = 0;
        for (int t = 1; t <= k; t ++) {
            tot += cnt[t];
            lyr += (ll)cnt[t] * min((ll)a, (ll)b * (t - 1));
            ans = min(ans, lyr + (ll)a * (n * m - zero - tot) + (ll)zero * b * t);
            if ((ll)b * (t - 1) >= a) break;
        }
        cout << ans << endl;
    }
    return 0;
}