#include <iostream>
#include <random>
#include <algorithm>
#include <unordered_map>

using namespace std;

const int N = 6e5 + 5;

string get(int n){
    random_device rd;
    mt19937 gen(rd());
    std::string seq = "RGB";
    vector<char> cs = {'R', 'G', 'B', '*'};
    uniform_int_distribution<> dis(0, 3);
    for (int i = 0; i < n - 3; i++)
        seq += cs[dis(gen)];
    std::shuffle(seq.begin(), seq.end(), gen);
    seq = " " + seq;
    return seq;
}

char And(char a, char b){
    return a == b ? a : '*';
}

char Or(char a, char b){
    if (a > b) swap(a, b);
    if (a == b) return a;
    if (a == '*') return b;
    if (a == 'B' && b == 'G') return 'R';
    if (a == 'B' && b == 'R') return 'G';
    return 'B';
}

int main() {
    int n, m;
    cin >> n >> m;
    string s = get(n);
    string seq = s;
    unordered_map<char, bool> mp;
    char ans;
    int cnt = 0;
    for (int i = 1; i < s.size(); i ++) {
        if (s[i] == '*') continue;
        if (cnt == 2 && mp.count(s[i]) == 0) {
            ans = s[i];
            break;
        }else if (mp.count(s[i]) == 0) mp[s[i]] = true, cnt ++;
    }
    for (int i = 1; i <= m; i ++){
        char op;
        int a, b;
        cin >> op >> a >> b;
        if (op == '|') s += Or(s[a], s[b]);
        else if (op == '&') s += And(s[a], s[b]);
    }
    char out = s[s.size() - 1];
    if (out == ans) cout << "ACCEPTED" << endl;
    else cout << "WRONG ANSWER" << endl;
    cout << "Input:" << seq << ", Output: " << out << ", Answer: " << ans << endl;
    return 0;
}