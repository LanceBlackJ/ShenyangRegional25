#include <iostream>

using namespace std;

void Or(int a, int b){
    printf("| %d %d\n", a, b);
}

void And(int a, int b){
    printf("& %d %d\n", a, b);
}

int main() {
    int n;
    cin >> n;
    cout << 6 * n - 1 << endl;
    Or(n, n), Or(n, n + 1);
    for (int i = 1; i < n; i ++)
        Or(n - i, n + i * 2), Or(n + i * 2 + 1, n + i * 2);
    And(3 * n, 3 * n);
    for (int i = 1; i < n; i ++) And(3 * n + i, 3 * n - i * 2);
    Or(3 * n, 3 * n);
    for (int i = 1; i < n; i ++) Or(3 * n + i, 3 * n - i * 2);
    Or(3 * n, 4 * n + 1);
    for (int i = 1; i < n; i ++)
        Or(5 * n + i * 2 - 1, 3 * n - i * 2), Or(5 * n + i * 2, 4 * n + i + 1);
    return 0;
}