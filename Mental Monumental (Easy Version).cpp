#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    for (int test = 0; test < t; ++test)
    {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; ++i)
        {
            cin >> a[i];
        }
        multiset<int> s(a.begin(), a.end());
        int ans = 0;
        for (int x = 0; x <= n; ++x)
        { // safe upper bound
            bool can = false;
            // try a == x
            auto it = s.find(x);
            if (it != s.end())
            {
                s.erase(it);
                can = true;
            }
            else
            {
                // smallest a >= 2*x + 1
                auto it2 = s.lower_bound(2 * x + 1);
                if (it2 != s.end())
                {
                    s.erase(it2);
                    can = true;
                }
            }
            if (!can)
            {
                break;
            }
            ans = x + 1;
        }
        cout << ans << '\n';
    }
    return 0;
}