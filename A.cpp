#include <iostream>

using namespace std;

typedef long long ll;
typedef unsigned long long ull;

ll gcd(ll a, ll b){
    return b == 0 ? a : gcd(b, a % b);
}

ll n, k, a, b;

bool check(ll mid){
    ll s = 0;
    for (ll d = 1; d * d <= 2 * k; d ++) {
        s += min(n - d, max(0ll, (mid - a * d * d - 2 * b * d) / (2 * a * d)));
        if (s >= k) return true;
    }
    return s >= k;
}

int main() {
    cin >> n >> k >> a >> b;
    ll l = 1, r = 5e18;
    while (l < r){
        ll mid = (ull)(l + r) >> 1;
        if (check(mid)) r = mid;
        else l = mid + 1;
    }
    ll g = gcd(l, a);
    a /= g, l /= g;
    cout << l << " " << a << endl;
    return 0;
}