#include <bits/stdc++.h>
using namespace std;

const long long NEG_INF = -(1LL << 60);

int n, k;
vector<int> a;
vector<int> freq;

vector<long long> dp_prev, dp_cur;

int cur_l = 1, cur_r = 0;
int distinct = 0;

void add_pos(int pos) {
    if (++freq[a[pos]] == 1) ++distinct;
}

void remove_pos(int pos) {
    if (--freq[a[pos]] == 0) --distinct;
}

void move_to(int l, int r) {
    while (cur_l > l) add_pos(--cur_l);
    while (cur_r < r) add_pos(++cur_r);
    while (cur_l < l) remove_pos(cur_l++);
    while (cur_r > r) remove_pos(cur_r--);
}

void compute(int left, int right, int opt_l, int opt_r) {
    if (left > right) return;

    int mid = (left + right) / 2;
    pair<long long,int> best = {NEG_INF, -1};

    int upper = min(mid - 1, opt_r);

    for (int j = opt_l; j <= upper; ++j) {
        move_to(j + 1, mid);
        long long candidate = dp_prev[j] + distinct;

        if (candidate > best.first) {
            best = {candidate, j};
        }
    }

    dp_cur[mid] = best.first;
    int opt = best.second;

    compute(left, mid - 1, opt_l, opt);
    compute(mid + 1, right, opt, opt_r);
}

int main() {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;

    a.resize(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> a[i];

    freq.assign(n + 1, 0);
    dp_prev.assign(n + 1, NEG_INF);
    dp_cur.assign(n + 1, NEG_INF);

    dp_prev[0] = 0;

    fill(freq.begin(), freq.end(), 0);
    int cur_distinct = 0;

    for (int i = 1; i <= n; i++) {
        if (++freq[a[i]] == 1)
            cur_distinct++;

        dp_prev[i] = cur_distinct;
    }

    if (k == 1) {
        cout << dp_prev[n];
        return 0;
    }

    for (int box = 2; box <= k; box++) {

        fill(dp_cur.begin(), dp_cur.end(), NEG_INF);

        fill(freq.begin(), freq.end(), 0);
        cur_l = 1;
        cur_r = 0;
        distinct = 0;

        compute(box, n, box - 1, n - 1);

        swap(dp_prev, dp_cur);
    }

    cout << dp_prev[n];

    return 0;
}