#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

void solve()
{
    int n;
    cin >> n;
    vector<int> a(n);
    map<int, int> freq;

    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
        freq[a[i]]++;
    }

    // Find the MEX of the whole array
    int m = 0;
    while (freq[m] > 0)
    {
        m++;
    }

    // Find the maximum element
    int max_all = *max_element(a.begin(), a.end());

    ll ans = 0;

    // Case 1: m == 0 (no 0 in array)
    // MEX is always 0, so we maximize sum of max values
    // Arrange in increasing order
    if (m == 0)
    {
        // Sort the array
        sort(a.begin(), a.end());
        int cur_max = -1;
        for (int i = 0; i < n; i++)
        {
            cur_max = max(cur_max, a[i]);
            ans += 0 + cur_max; // mex = 0
        }
        cout << ans << "\n";
        return;
    }

    // Case 2: m > 0
    // Build sequence 0, 1, 2, ..., m-1 first (m elements)
    // Sum of first m prefixes: sum_{i=1}^{m} (i + (i-1)) = sum_{i=1}^{m} (2i-1) = m^2
    ans += (ll)m * m;

    // Remaining elements: each contributes m + max_all
    ans += (ll)(n - m) * (m + max_all);

    cout << ans << "\n";
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}
