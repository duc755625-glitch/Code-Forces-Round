#include <bits/stdc++.h>
using namespace std;

using ll = long long;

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

        vector<ll> a(n);
        ll sum = 0;

        for (int i = 0; i < n; i++)
        {
            cin >> a[i];
            sum += a[i];
        }

        vector<ll> suf(n);

        suf[n - 1] = a[n - 1];

        for (int i = n - 2; i >= 0; i--)
        {
            suf[i] = min(a[i], suf[i + 1]);
        }

        ll base = 0;

        for (int i = 0; i < n; i++)
        {
            base += suf[i];
        }

        ll ans = sum - base;

        unordered_map<ll, int> freq;

        for (int i = 0; i < n; i++)
        {
            freq[suf[i]]++;
        }

        for (int i = 0; i < n; i++)
        {

            if (a[i] == suf[i])
            {

                int cnt = freq[a[i]];

                ans = max(ans, sum - base + cnt - 1);
            }
        }

        cout << ans << '\n';
    }
}