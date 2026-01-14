#include <iostream>

using namespace std;

bool f[411][14];
int cnt[411];

int main() {
    int n;
    cin >> n;
    while (n --){
        int a, b, c;
        cin >> a >> b >> c;
        if (f[a][b]) {
            cout << 0 << endl;
            continue;
        }
        f[a][b] = true;
        if (c >= 240){
            if (cnt[a] < 3) cout << b << endl;
            else cout << 0 << endl;
        }else cout << b << endl;
        cnt[a] ++;
    }
    return 0;
}