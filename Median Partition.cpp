#include <bits/stdc++.h>
using namespace std;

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
        vector<long long> a(n + 1);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        vector<long long> b(a.begin() + 1, a.end());
        nth_element(b.begin(), b.begin() + n / 2, b.end());
        long long x = b[n / 2]; // the only possible common median

        vector<int> prefL(n + 1, 0), prefE(n + 1, 0), prefG(n + 1, 0);
        for (int i = 1; i <= n; ++i)
        {
            prefL[i] = prefL[i - 1] + (a[i] < x);
            prefE[i] = prefE[i - 1] + (a[i] == x);
            prefG[i] = prefG[i - 1] + (a[i] > x);
        }

        auto ok = [&](int l, int r) -> bool
        {
            int len = r - l + 1;
            if (len % 2 == 0)
                return false;
            int lt = prefL[r] - prefL[l - 1];
            int eq = prefE[r] - prefE[l - 1];
            int gt = prefG[r] - prefG[l - 1];
            return eq > abs(gt - lt);
        };

        vector<int> dp(n + 1, -1e9);
        dp[0] = 0;

        for (int r = 1; r <= n; ++r)
        {
            for (int l = 1; l <= r; ++l)
            {
                if (ok(l, r))
                {
                    dp[r] = max(dp[r], dp[l - 1] + 1);
                }
            }
        }

        cout << dp[n] << '\n';
    }

    return 0;
}