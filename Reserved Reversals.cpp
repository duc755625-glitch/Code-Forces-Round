#include <bits/stdc++.h>
using namespace std;

bool checkParity(const vector<int> &a, int p)
{
    int oppMin = INT_MAX, oppMax = INT_MIN;
    for (int x : a)
    {
        if ((x & 1) != p)
        {
            oppMin = min(oppMin, x);
            oppMax = max(oppMax, x);
        }
    }

    int mx = INT_MIN;
    for (int x : a)
    {
        if ((x & 1) == p)
        {
            if (mx > x)
            {
                if (!(oppMin < x || oppMax > mx))
                    return false;
            }
            mx = max(mx, x);
        }
    }
    return true;
}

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
        for (int &x : a)
            cin >> x;

        bool ok = checkParity(a, 0) && checkParity(a, 1);
        cout << (ok ? "YES\n" : "NO\n");
    }
    return 0;
}