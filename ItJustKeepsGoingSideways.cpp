#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Fenwick
{
    int n;
    vector<ll> bit;

    Fenwick(int n) : n(n), bit(n + 1, 0) {}

    void add(int idx, ll val)
    {
        for (++idx; idx <= n; idx += idx & -idx)
            bit[idx] += val;
    }

    ll sum(int idx)
    {
        ll r = 0;
        for (++idx; idx > 0; idx -= idx & -idx)
            r += bit[idx];
        return r;
    }

    ll rangeSum(int l, int r)
    {
        if (l > r)
            return 0;
        return sum(r) - (l ? sum(l - 1) : 0);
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

        vector<ll> a(n), vals;

        for (int i = 0; i < n; i++)
        {
            cin >> a[i];
            vals.push_back(a[i]);
        }

        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());

        auto get = [&](ll x)
        {
            return lower_bound(vals.begin(), vals.end(), x) - vals.begin();
        };

        int m = vals.size();

        ll base = 0;

        // compute base
        Fenwick cnt(m), sum(m);

        for (int i = n - 1; i >= 0; i--)
        {

            int id = get(a[i]);

            ll smallerCnt = cnt.sum(id - 1);
            ll smallerSum = sum.sum(id - 1);

            base += smallerCnt * a[i] - smallerSum;

            cnt.add(id, 1);
            sum.add(id, a[i]);
        }

        vector<ll> gain(n, 0), loss(n, 0);

        // left >= a[i]
        Fenwick left(m);

        for (int i = 0; i < n; i++)
        {

            int id = get(a[i]);

            gain[i] = left.rangeSum(id, m - 1);

            left.add(id, 1);
        }

        // right < a[i]
        Fenwick right(m);

        for (int i = n - 1; i >= 0; i--)
        {

            int id = get(a[i]);

            loss[i] = right.rangeSum(0, id - 1);

            right.add(id, 1);
        }

        ll ans = base;

        for (int i = 0; i < n; i++)
        {
            ans = max(ans, base + gain[i] - loss[i]);
        }

        cout << ans << '\n';
    }
}