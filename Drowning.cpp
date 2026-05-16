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

        vector<ll> a(n + 1);
        vector<ll> pref(n + 1, 0);

        for (int i = 1; i <= n; i++)
        {
            cin >> a[i];

            if (i & 1)
                pref[i] = pref[i - 1] + a[i];
            else
                pref[i] = pref[i - 1] - a[i];
        }

        vector<ll> vals = pref;

        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());

        auto get = [&](ll x)
        {
            return lower_bound(vals.begin(), vals.end(), x) - vals.begin();
        };

        int m = vals.size();

        Fenwick evenBIT(m), oddBIT(m);

        ll ans = 0;

        // prefix 0 is even index
        evenBIT.add(get(pref[0]), 1);

        for (int r = 1; r <= n; r++)
        {

            int id = get(pref[r]);

            if (r & 1)
            {
                // need even prefixes < pref[r]
                ans += evenBIT.sum(id - 1);
            }
            else
            {
                // need odd prefixes > pref[r]
                ans += oddBIT.rangeSum(id + 1, m - 1);
            }

            if (r & 1)
                oddBIT.add(id, 1);
            else
                evenBIT.add(id, 1);
        }

        cout << ans << '\n';
    }
}