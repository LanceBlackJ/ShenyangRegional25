#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

const int N = 2e5 + 5;

int n, m, mod;
int a[N], b[N], len;
int pos[N], sz;
int ans[N];

struct Query {
    int id, l, r, v;
} qs[N];

int stt[N], ed[N];
int qcnt[N];
Query sqs[N];

struct Node {
    int l, r;
} c[N];

struct Rbk {
    int x, l, r;
} rbk[N];

int cnt[N];
int pl[N];
int len1, pos1, len2, pos2;
int top;

int dis(int x, int y) {
    return y >= x ? y - x : y + mod - x;
}

inline bool check(int l, int r, int x) {
    if (l <= r) return x >= l && x <= r;
    return x >= l || x <= r;
}

void update(int pos, int v) {
    if (v > len1) len2 = len1, pos2 = pos1, len1 = v, pos1 = pos;
    else if (v > len2) len2 = v, pos2 = pos;
}

void remove(int x, bool rollback) {
    cnt[x] --;
    if (cnt[x]) return;
    int curl = c[x].l, curr = c[x].r;
    if (rollback) rbk[++top] = {x, curl, curr};
    pl[curl] += pl[x];
    c[curl].r = curr;
    c[curr].l = curl;
    if ((curl == pos1 && x == pos2) || (curl == pos2 && x == pos1) || (curl == pos1 && pos2 == -1) || (x == pos1 && pos2 == -1)) {
        len1 = (len1 > pl[curl]) ? len1 : pl[curl];
        pos1 = curl;
        len2 = 0;
        pos2 = -1;
    } else if (curl == pos1 || x == pos1)
        len1 = (len1 > pl[curl]) ? len1 : pl[curl], pos1 = curl;
    else update(curl, pl[curl]);
}

bool cmp(const Query &a, const Query &b) {
    return a.r > b.r;
}

int main() {
    cin >> n >> m >> mod;
    sz = (n > (int)sqrt(m) ? n / (int)sqrt(m) : 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        b[i] = a[i];
        pos[i] = (i + sz - 1) / sz;
    }
    sort(b + 1, b + n + 1);
    len = unique(b + 1, b + n + 1) - b - 1;
    for (int i = 1; i <= n; i ++)
        a[i] = lower_bound(b + 1, b + len + 1, a[i]) - b;
    for (int i = 1; i <= m; i++) {
        cin >> qs[i].l >> qs[i].r >> qs[i].v;
        qs[i].id = i;
    }
    for (int i = 1; i <= m; i ++) qcnt[pos[qs[i].l]]++;
    int cur_pos = 1;
    for (int i = 1; i <= pos[n]; i ++) {
        stt[i] = cur_pos;
        ed[i] = cur_pos;
        cur_pos += qcnt[i];
    }
    for (int i = 1; i <= m; i ++) sqs[ed[pos[qs[i].l]]++] = qs[i];
    for (int i = 1; i <= pos[n]; i++) {
        int start = stt[i];
        int count = ed[i] - start;
        if (count) sort(sqs + start, sqs + start + count, cmp);
    }
    for (int idx = 1; idx <= pos[n]; idx ++) {
        int start = stt[idx];
        int end = ed[idx];
        int L = (idx - 1) * sz + 1;
        for (int i = 1; i <= len; i++) cnt[i] = 0, c[i].l = 0, c[i].r = 0, pl[i] = 0;
        for (int i = L; i <= n; i++) cnt[a[i]] ++;
        int first = -1, last = -1;
        len1 = 0, pos1 = -1, len2 = 0, pos2 = -1;
        for (int i = 1; i <= len; i++) {
            if (cnt[i]) {
                if (first == -1) first = i;
                if (last != -1) {
                    pl[last] = b[i] - b[last];
                    update(last, pl[last]);
                    c[i].l = last, c[last].r = i;
                }
                last = i;
            }
        }
        if (first != -1) {
            pl[last] = (first == last) ? mod : b[first] + mod - b[last];
            update(last, pl[last]);
            c[first].l = last;
            c[last].r = first;
        }
        int R = n;
        for (int i = start; i < end; i++) {
            Query query = sqs[i];
            top = 0;
            while (R > query.r) remove(a[R --], false);
            int tlen1 = len1, tpos1 = pos1;
            int tlen2 = len2, tpos2 = pos2;
            while (L < query.l) remove(a[L ++], true);
            if (len1 == mod) {
                int v = b[pos1];
                if (v == query.v) ans[query.id] = 0;
                else {
                    int d1 = dis(v, query.v);
                    int d2 = dis(query.v, v);
                    ans[query.id] = mod - (d1 > d2 ? d1 : d2);
                }
            } else {
                int v = b[pos1];
                int nxtv = b[c[pos1].r];
                if (!check(v, nxtv, query.v)) ans[query.id] = mod - len1;
                else {
                    int d1 = dis(v, query.v);
                    int d2 = dis(query.v, nxtv);
                    int max_val = d1 > d2 ? d1 : d2;
                    if (len2 > max_val) max_val = len2;
                    ans[query.id] = mod - max_val;
                }
            }
            len1 = tlen1, pos1 = tpos1, len2 = tlen2, pos2 = tpos2;
            while (L > (idx - 1) * sz + 1) cnt[a[-- L]] ++;
            while (top) {
                int x = rbk[top].x, l = rbk[top].l, r = rbk[top].r;
                c[l].r = x, c[r].l = x;
                pl[l] -= pl[x];
                top --;
            }
        }
    }
    for (int i = 1; i <= m; i++)
        printf("%d\n", ans[i]);
    return 0;
}