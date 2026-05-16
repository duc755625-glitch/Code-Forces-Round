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

        string a, b;
        cin >> a >> b;

        int p = 0;
        int d = 0;

        bool ok = true;

        for (int i = 0; i < n; i++)
        {

            if (a[i] == '(' && b[i] == '(')
            {
                p++;
            }
            else if (a[i] == ')' && b[i] == ')')
            {
                p--;
            }
            else
            {
                d++;
            }

            if (p < (d & 1))
            {
                ok = false;
            }
        }

        if (p != 0)
            ok = false;

        cout << (ok ? "YES" : "NO") << '\n';
    }
}