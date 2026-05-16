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
        vector<long long> a(n + 1), suf(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        for (int i = n - 1; i >= 1; --i)
        {
            suf[i] = suf[i + 1] + a[i];
        }

        vector<int> ord(n);
        iota(ord.begin(), ord.end(), 1);

        sort(ord.begin(), ord.end(), [&](int i, int j)
             {
            if (suf[i] != suf[j]) return suf[i] < suf[j];
            return i < j; });

        vector<int> p(n + 1);
        for (int i = 0; i < n; ++i)
        {
            p[ord[i]] = i + 1;
        }

        for (int i = 1; i <= n; ++i)
        {
            cout << p[i] << (i == n ? '\n' : ' ');
        }
    }
    return 0;
}