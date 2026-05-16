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

        vector<int> B, T, H, N;

        for (int i = 0; i < n; i++)
        {
            int x;
            cin >> x;

            bool d2 = (x % 2 == 0);
            bool d3 = (x % 3 == 0);

            if (d2 && d3)
                B.push_back(x);
            else if (d2)
                T.push_back(x);
            else if (d3)
                H.push_back(x);
            else
                N.push_back(x);
        }

        for (int x : B)
            cout << x << ' ';
        for (int x : T)
            cout << x << ' ';
        for (int x : N)
            cout << x << ' ';
        for (int x : H)
            cout << x << ' ';

        cout << '\n';
    }

    return 0;
}