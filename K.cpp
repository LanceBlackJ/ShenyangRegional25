#include <iostream>
#include <algorithm>
#define x first
#define y second

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

const int N = 1e5 + 5;

pii p[N], q[N];

int main() {
    int n, s;
    cin >> n >> s;
    ll dx = 0, dy = 0;
    for (int i = 1; i <= n; i ++){
        cin >> p[i].x >> p[i].y >> q[i].x >> q[i].y;
        dx += q[i].x - p[i].x;
        dy += q[i].y - p[i].y;
    }
    dx = dx / 2 + p[s].x, dy = dy / 2 + p[s].y;
    for (int i = 1; i <= n; i ++){
        if (q[i].x == dx && q[i].y == dy) {
            cout << i << endl;
            break;
        }
    }
    return 0;
}