#include <iostream>

using namespace std;

struct P{
    double a, b;
    int id;
} p[9], t[9];

bool st[9];
double ans;

void dfs(int idx){
    if (idx == 9){
        double p11 = t[1].a / (t[1].a + t[2].b);
        double p12 = t[2].b / (t[1].a + t[2].b);
        double p13 = t[3].a / (t[3].a + t[4].b);
        double p14 = t[4].b / (t[3].a + t[4].b);
        double p15 = t[5].a / (t[5].a + t[6].b);
        double p16 = t[6].b / (t[5].a + t[6].b);
        double p17 = t[7].a / (t[7].a + t[8].b);
        double p18 = t[8].b / (t[7].a + t[8].b);
        double p21 = p11 * (p13 * (t[1].a / (t[1].a + t[3].b)) + p14 * (t[1].a / (t[1].a + t[4].b)));
        double p22 = p12 * (p13 * (t[2].a / (t[2].a + t[3].b)) + p14 * (t[2].a / (t[2].a + t[4].b)));
        double p23 = p13 * (p11 * (t[3].b / (t[1].a + t[3].b)) + p12 * (t[3].b / (t[2].a + t[3].b)));
        double p24 = p14 * (p11 * (t[4].b / (t[1].a + t[4].b)) + p12 * (t[4].b / (t[2].a + t[4].b)));
        double p25 = p15 * (p17 * (t[5].a / (t[5].a + t[7].b)) + p18 * (t[5].a / (t[5].a + t[8].b)));
        double p26 = p16 * (p17 * (t[6].a / (t[6].a + t[7].b)) + p18 * (t[6].a / (t[6].a + t[8].b)));
        double p27 = p17 * (p15 * (t[7].b / (t[5].a + t[7].b)) + p16 * (t[7].b / (t[6].a + t[7].b)));
        double p28 = p18 * (p15 * (t[8].b / (t[5].a + t[8].b)) + p16 * (t[8].b / (t[6].a + t[8].b)));
        double p31 = p21 * (p25 * (t[1].a / (t[1].a + t[5].b)) + p26 * (t[1].a / (t[1].a + t[6].b)) + p27 * (t[1].a / (t[1].a + t[7].b)) + p28 * (t[1].a / (t[1].a + t[8].b)));
        double p32 = p22 * (p25 * (t[2].a / (t[2].a + t[5].b)) + p26 * (t[2].a / (t[2].a + t[6].b)) + p27 * (t[2].a / (t[2].a + t[7].b)) + p28 * (t[2].a / (t[2].a + t[8].b)));
        double p33 = p23 * (p25 * (t[3].a / (t[3].a + t[5].b)) + p26 * (t[3].a / (t[3].a + t[6].b)) + p27 * (t[3].a / (t[3].a + t[7].b)) + p28 * (t[3].a / (t[3].a + t[8].b)));
        double p34 = p24 * (p25 * (t[4].a / (t[4].a + t[5].b)) + p26 * (t[4].a / (t[4].a + t[6].b)) + p27 * (t[4].a / (t[4].a + t[7].b)) + p28 * (t[4].a / (t[4].a + t[8].b)));
        double p35 = p25 * (p21 * (t[5].b / (t[5].b + t[1].a)) + p22 * (t[5].b / (t[5].b + t[2].a)) + p23 * (t[5].b / (t[5].b + t[3].a)) + p24 * (t[5].b / (t[5].b + t[4].a)));
        double p36 = p26 * (p21 * (t[6].b / (t[6].b + t[1].a)) + p22 * (t[6].b / (t[6].b + t[2].a)) + p23 * (t[6].b / (t[6].b + t[3].a)) + p24 * (t[6].b / (t[6].b + t[4].a)));
        double p37 = p27 * (p21 * (t[7].b / (t[7].b + t[1].a)) + p22 * (t[7].b / (t[7].b + t[2].a)) + p23 * (t[7].b / (t[7].b + t[3].a)) + p24 * (t[7].b / (t[7].b + t[4].a)));
        double p38 = p28 * (p21 * (t[8].b / (t[8].b + t[1].a)) + p22 * (t[8].b / (t[8].b + t[2].a)) + p23 * (t[8].b / (t[8].b + t[3].a)) + p24 * (t[8].b / (t[8].b + t[4].a)));
        if (t[1].id == 1) ans = max(ans, p31);
        if (t[2].id == 1) ans = max(ans, p32);
        if (t[3].id == 1) ans = max(ans, p33);
        if (t[4].id == 1) ans = max(ans, p34);
        if (t[5].id == 1) ans = max(ans, p35);
        if (t[6].id == 1) ans = max(ans, p36);
        if (t[7].id == 1) ans = max(ans, p37);
        if (t[8].id == 1) ans = max(ans, p38);
        return ;
    }
    for (int i = 1; i <= 8; i ++){
        if (st[i]) continue;
        st[i] = true;
        t[idx] = p[i];
        dfs(idx + 1);
        st[i] = false;
    }
}

int main() {
    for (int i = 1; i <= 8; i ++) {
        cin >> p[i].a >> p[i].b;
        p[i].id = i;
    }
    dfs(1);
    printf("%.10f", ans);
    return 0;
}