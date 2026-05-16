#include <bits/stdc++.h>
using namespace std;

struct SegTree
{
    static const long long INF = (long long)4e18;
    int n;
    vector<long long> mn, lz;

    SegTree(int n = 0) { init(n); }

    void init(int n_)
    {
        n = n_;
        mn.assign(4 * (n + 5), 0);
        lz.assign(4 * (n + 5), 0);
    }

    void push(int v)
    {
        if (lz[v] == 0)
            return;
        for (int u : {v << 1, v << 1 | 1})
        {
            mn[u] += lz[v];
            lz[u] += lz[v];
        }
        lz[v] = 0;
    }

    void add(int v, int tl, int tr, int l, int r, long long val)
    {
        if (l > r)
            return;
        if (l == tl && r == tr)
        {
            mn[v] += val;
            lz[v] += val;
            return;
        }
        push(v);
        int tm = (tl + tr) >> 1;
        add(v << 1, tl, tm, l, min(r, tm), val);
        add(v << 1 | 1, tm + 1, tr, max(l, tm + 1), r, val);
        mn[v] = min(mn[v << 1], mn[v << 1 | 1]);
    }

    long long query(int v, int tl, int tr, int l, int r)
    {
        if (l > r)
            return INF;
        if (l == tl && r == tr)
            return mn[v];
        push(v);
        int tm = (tl + tr) >> 1;
        return min(query(v << 1, tl, tm, l, min(r, tm)),
                   query(v << 1 | 1, tm + 1, tr, max(l, tm + 1), r));
    }

    void add(int l, int r, long long val) { add(1, 0, n, l, r, val); }
    long long query(int l, int r) { return query(1, 0, n, l, r); }

    void point_set(int pos, long long val)
    {
        long long cur = query(pos, pos);
        add(pos, pos, val - cur);
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int &x : a)
            cin >> x;

        SegTree st(n + 2);
        vector<int> cnt(n + 2, 0);

        int cur = 0;      // current answer for processed prefix
        st.add(0, 0, -1); // receiver 0 is needed initially

        for (int x : a)
        {
            if (x > cur || x > n || (x <= n && cnt[x] > 0))
            {
                int r = (x - 1) / 2;
                if (r >= 0)
                    st.add(0, min(r, n), +1);
            }
            else
            {
                st.point_set(x, SegTree::INF);
                st.add(0, x, +1);
            }

            if (x <= n)
                cnt[x]++;

            while (cur < n && st.query(0, cur) >= 0)
            {
                ++cur;
                st.add(0, cur, -1);
                if (cnt[cur])
                {
                    st.point_set(cur, SegTree::INF);
                    st.add(0, (cur - 1) / 2, -1);
                    st.add(0, cur, +1);
                }
            }

            cout << cur << ' ';
        }
        cout << '\n';
    }
    return 0;
}