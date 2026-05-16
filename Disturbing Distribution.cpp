#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 676767677;
static const long long INF = (1LL << 60);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;
        vector<int> a(n);

        for (int i = 0; i < n; i++)
            cin >> a[i];

        // dp[v] = minimal cost of a subsequence ending with value v
        vector<long long> dp(101, INF);

        for (int i = 0; i < n; i++)
        {
            vector<long long> ndp = dp;

            // start new subsequence
            ndp[a[i]] = min(ndp[a[i]], (long long)a[i]);

            // extend existing subsequences
            for (int v = 1; v <= a[i]; v++)
            {
                if (dp[v] == INF)
                    continue;
                ndp[a[i]] = min(ndp[a[i]], dp[v] * a[i]);
            }

            dp = ndp;
        }

        long long ans = INF;
        for (int v = 1; v <= 100; v++)
        {
            ans = min(ans, dp[v]);
        }

        cout << (ans % MOD) << "\n";
    }
}