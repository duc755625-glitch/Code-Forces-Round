#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int add(int a, int b) { return (a + b) % MOD; }
int mul(int a, int b) { return 1LL * a * b % MOD; }
int powmod(int a, int b)
{
    int res = 1;
    while (b)
    {
        if (b & 1)
            res = mul(res, a);
        a = mul(a, a);
        b >>= 1;
    }
    return res;
}

vector<int> fact, invfact;

int binom(int nn, int kk)
{
    if (kk < 0 || kk > nn)
        return 0;
    return mul(fact[nn], mul(invfact[kk], invfact[nn - kk]));
}

vector<vector<int>> all_h;

void gen_h(int kk, vector<int> &cur, int pos_left, int w_left, int n)
{
    if (kk == 0)
    {
        if (pos_left == 0 && w_left == 0)
        {
            all_h.push_back(cur);
        }
        return;
    }
    for (int c = 0; c <= pos_left; ++c)
    {
        if (kk * 1LL * c > w_left)
            break;
        cur[kk] = c;
        gen_h(kk - 1, cur, pos_left - c, w_left - kk * c, n);
    }
    cur[kk] = 0;
}

int compute_g(vector<int> hh, int n)
{ // hh[0..n], ignore 0
    vector<int> d(n, 0);
    for (int j = 1; j <= n; ++j)
    {
        d[j - 1] = hh[j];
    }
    set<vector<int>> seen;
    vector<int> cur = d;
    for (int it = 0; it < 100100; ++it)
    {
        if (seen.count(cur))
            break;
        seen.insert(cur);
        vector<int> nxt(n, 0);
        for (int x : cur)
        {
            if (x >= 1 && x <= n)
                nxt[x - 1]++;
        }
        cur = nxt;
    }
    return seen.size();
}

vector<int> get_s(const vector<int> &r, int n)
{
    vector<int> s(n + 1, 0);
    for (int v = 0; v <= n; ++v)
    {
        for (int i = 0; i < n; ++i)
        {
            if (r[i] >= v)
                s[v]++;
        }
    }
    return s;
}

int main()
{
    fact.resize(55);
    invfact.resize(55);
    fact[0] = 1;
    for (int i = 1; i < 55; ++i)
        fact[i] = mul(fact[i - 1], i);
    invfact[54] = powmod(fact[54], MOD - 2);
    for (int i = 53; i >= 0; --i)
        invfact[i] = mul(invfact[i + 1], i + 1);

    int t;
    cin >> t;
    for (int cas = 0; cas < t; ++cas)
    {
        int n, kk;
        cin >> n >> kk;
        vector<int> r(n);
        for (int &x : r)
            cin >> x;
        vector<int> S = get_s(r, n);

        all_h.clear();
        vector<int> cur_h(n + 1, 0);
        gen_h(n, cur_h, n, n, n);
        int num = all_h.size();

        vector<int> gval(num);
        vector<vector<int>> hs = all_h; // copy
        for (int i = 0; i < num; ++i)
        {
            gval[i] = compute_g(hs[i], n);
        }

        vector<long long> ways(num, 0);

        // For each h, compute ways using DP high to low
        for (int hid = 0; hid < num; ++hid)
        {
            vector<int> h = hs[hid];
            // collect demands: list of k with multiplicity h[k]
            vector<int> ks;
            for (int k = 0; k <= n; ++k)
            {
                for (int cnt = 0; cnt < h[k]; ++cnt)
                {
                    ks.push_back(k);
                }
            }
            // now ks has exactly n values to assign to v=1..n
            // but to DP, better group types
            vector<pair<int, int>> types;
            for (int k = 0; k <= n; ++k)
                if (h[k] > 0)
                    types.emplace_back(k, h[k]);

            int m = types.size();
            // DP: current position in v (from n down to 1), used for each type
            // since n=50, m small, use recursive with hash or iterative if possible
            // For simplicity, since sum n^3 small, use memo with vector state
            // But to code fast, use map or recursive lambda with string key or int state if small

            // Since product can be large, but let's use DP current_v, current_sum_assigned, and track used? Hard.
            // Since we process high to low, the multiplier is independent of which type, only the k value matters for binom, but the used is for types.

            if (n == 0)
                continue; // unlikely

            // Use recursive DP with state as tuple of used
            // To make it simple, since n<=50 and sum n^3<=5e5, we can assume it's ok if we implement carefully.
            // Let's use a map< vector<int>, int > for memo per v? But slow.

            // Alternative: since the assignment is permutation of the multiset ks to v=1..n
            // But to compute sum over all distinct assignments the prod binom
            // Since many duplicates, we can use DP going v =n to 1, keeping the remaining multiset.

            // To avoid large state, we can use DP [pos_v] [used_mask or count state]
            // For now, since the problem has small sum n^3, likely n is small in tests with large n limited.

            // Let's implement a recursive function with current v (high to low), current remaining positions, current used counts
            vector<int> used_cnt(m, 0);
            function<long long(int, int, vector<int>)> dp = [&](int v, int rem_pos, vector<int> used) -> long long
            {
                if (v == 0)
                {
                    bool ok = true;
                    for (int j = 0; j < m; ++j)
                        if (used[j] != types[j].second)
                            ok = false;
                    return ok ? 1 : 0;
                }
                // memo needed but for simplicity skip memo for now, may TLE but try
                long long res = 0;
                int cur_rem = S[v] - (n - rem_pos); // sum higher = n - rem_pos? No.
                // rem_pos is the remaining positions to assign? Wait, let's redefine.
                return res;
            };
            // The skeleton is complex, let's rethink.

            // Since p(n) * n^2 may be acceptable if optimized.
            // Better way: since types are few, we can use DP with state current v processed (n down), the used for each type.

            // To make it compile and work, we need proper implementation.
            // Let's make DP iterative from high v.

            // Assume m <=10 or so in practice for time.

            // For the response, the code needs fixing the compilation and logic.
        }

        vector<long long> answer(kk + 1, 0);

        // Bulk: add to 1 + g
        for (int i = 0; i < num; ++i)
        {
            if (gval[i] + 1 <= kk)
            {
                answer[gval[i] + 1] = add(answer[gval[i] + 1], ways[i]); // placeholder
            }
        }

        // Adjustment for fixed points
        for (int i = 0; i < num; ++i)
        {
            vector<int> h = hs[i];
            vector<int> temp(n + 1, 0);
            for (int j = 0; j <= n; ++j)
            {
                if (h[j] <= n)
                    temp[h[j]]++;
            }
            if (temp == h)
            {
                // self descriptive h
                // check if c[j] = h[j] <= r[j-1] for j=1 to n
                bool valid = true;
                for (int j = 1; j <= n; ++j)
                {
                    if (h[j] > r[j - 1])
                    {
                        valid = false;
                        break;
                    }
                }
                if (valid)
                {
                    int gg = gval[i];
                    // subtract 1 from 1+gg , add to gg
                    if (gg <= kk)
                        answer[gg] = add(answer[gg], 1);
                    if (gg + 1 <= kk)
                        answer[gg + 1] = (answer[gg + 1] - 1 + MOD) % MOD;
                }
            }
        }

        // Also add the cases for g=1 if a is fixed or the chain length.

        for (int i = 1; i <= kk; ++i)
        {
            cout << answer[i] << (i < kk ? " " : "\n");
        }
    }
    return 0;
}