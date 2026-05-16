#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 998244353;
static const int MAXN = 2000005;

long long fac[MAXN];

inline long long norm(long long x)
{
    x %= MOD;
    if (x < 0)
        x += MOD;
    return x;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    fac[0] = 1;
    for (int i = 1; i < MAXN; ++i)
        fac[i] = fac[i - 1] * i % MOD;

    int T;
    cin >> T;
    while (T--)
    {
        int n, q;
        cin >> n >> q;

        vector<int> cnt(n + 1, 0), cur(n + 1, 0);
        for (int i = 1; i <= n; ++i)
        {
            int g = std::gcd(i, n);
            cnt[g]++;
        }

        long long ways = 1;                              // B
        long long zeroCnt = n;                           // Z
        long long zeroSum = 1LL * n * (n - 1) / 2 % MOD; // sum(n - i) over zero positions, 1-indexed
        bool bad = false;

        bool fixedN = false;
        int posN = -1; // 1-indexed

        long long halfPair = 1LL * (n - 1) * (n - 2) % MOD * ((MOD + 1) / 2) % MOD;
        halfPair = halfPair * ((MOD + 1) / 2) % MOD; // C(n-1,2)/2

        while (q--)
        {
            int i, x;
            cin >> i >> x;

            long long contrib = n - i; // contribution of this position to zeroSum
            zeroCnt--;
            zeroSum = norm(zeroSum - contrib);

            if (x == n)
            {
                fixedN = true;
                posN = i;
            }
            else
            {
                if (!bad)
                {
                    if (cur[x] == cnt[x])
                    {
                        bad = true;
                    }
                    else
                    {
                        ways = ways * (cnt[x] - cur[x]) % MOD;
                    }
                }
                cur[x]++;
            }

            long long ans = 0;
            if (!bad)
            {
                if (fixedN)
                {
                    // B * Z! * (halfPair + (n - posN))
                    ans = ways * fac[zeroCnt] % MOD;
                    ans = ans * norm(halfPair + (n - posN)) % MOD;
                }
                else
                {
                    // Need at least one zero position for n
                    if (zeroCnt > 0)
                    {
                        long long inside = (zeroCnt % MOD) * halfPair % MOD;
                        inside = norm(inside + zeroSum);
                        ans = ways * fac[zeroCnt - 1] % MOD;
                        ans = ans * inside % MOD;
                    }
                    else
                    {
                        ans = 0;
                    }
                }
            }

            cout << ans % MOD << '\n';
        }
    }
    return 0;
}