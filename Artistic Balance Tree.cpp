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
        int n, m;
        cin >> n >> m;

        vector<long long> a(n + 1);
        long long total = 0;
        for (int i = 1; i <= n; ++i)
        {
            cin >> a[i];
            total += a[i];
        }

        vector<int> x(m);
        int cnt[2] = {0, 0};
        for (int i = 0; i < m; ++i)
        {
            cin >> x[i];
            cnt[x[i] & 1]++;
        }

        vector<long long> vals[2];
        for (int i = 1; i <= n; ++i)
        {
            vals[i & 1].push_back(a[i]);
        }

        long long marked = 0;
        for (int p = 0; p < 2; ++p)
        {
            sort(vals[p].rbegin(), vals[p].rend());
            int take = min(cnt[p], (int)vals[p].size());
            for (int i = 0; i < take; ++i)
            {
                if (vals[p][i] > 0)
                    marked += vals[p][i];
                else
                    break;
            }
        }

        cout << total - marked << '\n';
    }
    return 0;
}