#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> a;

int solve(int l, int r)
{
    vector<bool> vis(n + 1, false);

    while (l >= 0 && r < 2 * n && a[l] == a[r])
    {
        vis[a[l]] = true;
        l--;
        r++;
    }

    int mex = 0;
    while (vis[mex])
        mex++;

    return mex;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
    {
        cin >> n;

        a.assign(2 * n, 0);

        int x = -1, y = -1;

        for (int i = 0; i < 2 * n; i++)
        {
            cin >> a[i];

            if (a[i] == 0)
            {
                if (x == -1)
                    x = i;
                else
                    y = i;
            }
        }

        int ans = max({solve(x, x),
                       solve(y, y),
                       solve((x + y) / 2, (x + y + 1) / 2)});

        cout << ans << '\n';
    }

    return 0;
}