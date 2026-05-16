#include <bits/stdc++.h>
using namespace std;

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
        vector<int> p(n);

        for (int i = 0; i < n; i++)
            cin >> p[i];

        long long ans = 0;

        for (int l = 0; l < n; l++)
        {
            int g = 0;
            int mx = 0;
            int mn = INT_MAX;

            for (int r = l; r < n; r++)
            {
                g = std::gcd(g, p[r]);
                mx = max(mx, p[r]);
                mn = min(mn, p[r]);

                if (mx - mn == g)
                {
                    ans++;
                }

                // pruning: gcd only decreases, but difference grows
                if (mx - mn > g)
                    break;
            }
        }

        cout << ans << "\n";
    }
}