#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int MAXV = 1'000'000 + 5;

struct CustomHash
{
    static uint64_t splitmix64(uint64_t x)
    {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const
    {
        static const uint64_t FIXED_RANDOM =
            chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};

struct Node
{
    int cnt = 0;   // how many inserted strings pass through this node
    int head = -1; // adjacency list head
    int deg = 0;   // number of children
};

long long modpow(long long a, long long e)
{
    long long r = 1 % MOD;
    a %= MOD;
    while (e > 0)
    {
        if (e & 1)
            r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

// Even Manacher: d2[i] = max k such that a[i-k .. i+k-1] is a palindrome.
vector<int> manacher_even(const vector<int> &a)
{
    int n = (int)a.size();
    vector<int> d2(n);
    int l = 0, r = -1;
    for (int i = 0; i < n; ++i)
    {
        int k = (i > r) ? 0 : min(d2[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && a[i - k - 1] == a[i + k])
            ++k;
        d2[i] = k;
        if (i + k - 1 > r)
        {
            l = i - k;
            r = i + k - 1;
        }
    }
    return d2;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // factorials up to 1e6
    static vector<long long> fact(MAXV);
    fact[0] = 1;
    for (int i = 1; i < MAXV; ++i)
        fact[i] = fact[i - 1] * i % MOD;

    int T;
    cin >> T;
    while (T--)
    {
        int n, m;
        cin >> n >> m;
        vector<int> a(n);
        for (int &x : a)
            cin >> x;

        // base = # even palindromic subarrays entirely inside a
        auto d2 = manacher_even(a);
        long long base = 0;
        for (int x : d2)
            base += x;

        // longest distinct suffix start for every prefix
        vector<int> left(n);
        vector<int> last(m + 1, -1);
        int L = 0;
        for (int i = 0; i < n; ++i)
        {
            L = max(L, last[a[i]] + 1);
            left[i] = L;
            last[a[i]] = i;
        }

        // Trie
        vector<Node> nodes;
        nodes.reserve(2 * n + 5);
        nodes.push_back(Node());

        vector<int> to, nxt;
        to.reserve(2 * n + 5);
        nxt.reserve(2 * n + 5);

        unordered_map<uint64_t, int, CustomHash> mp;
        mp.reserve(4 * n + 10);
        mp.max_load_factor(0.7f);

        auto key = [](int u, int x) -> uint64_t
        {
            // x <= 1e6 < 2^20, node count also <= 1e6
            return (uint64_t(u) << 20) | uint64_t(x);
        };

        long long rootEmpty = 0;   // empty reversed S
        long long insertedLen = 0; // total inserted characters

        auto addPathReversed = [&](int l, int r)
        {
            if (l > r)
            {
                ++rootEmpty;
                return;
            }
            int u = 0;
            for (int i = r; i >= l; --i)
            {
                uint64_t k = key(u, a[i]);
                auto it = mp.find(k);
                if (it == mp.end())
                {
                    int v = (int)nodes.size();
                    nodes.push_back(Node());
                    mp.emplace(k, v);

                    to.push_back(v);
                    nxt.push_back(nodes[u].head);
                    nodes[u].head = (int)to.size() - 1;
                    nodes[u].deg++;

                    u = v;
                }
                else
                {
                    u = it->second;
                }
                nodes[u].cnt++;
                ++insertedLen;
            }
        };

        // 1) empty R: use the longest distinct suffix of the whole array
        addPathReversed(left[n - 1], n - 1);

        // 2) every non-empty even palindromic suffix R of a
        for (int i = 0; i < n; ++i)
        {
            int k = d2[i];
            if (k > 0 && i + k == n)
            {
                int s = i - k; // 0-based start of the palindromic suffix R

                // segment immediately left of R is a[0..s-1]
                // take the longest distinct suffix of that prefix
                if (s == 0)
                    addPathReversed(1, 0); // empty
                else
                    addPathReversed(left[s - 1], s - 1);
            }
        }

        int maxSum = (int)(insertedLen + rootEmpty + 5);
        vector<long long> hist(maxSum, 0);

        struct Frame
        {
            int u, dep, edge;
            int sum;
            bool entered;
        };

        vector<Frame> st;
        st.push_back({0, 0, nodes[0].head, (int)rootEmpty, false});

        while (!st.empty())
        {
            auto &f = st.back();

            if (!f.entered)
            {
                f.entered = true;
                if (f.dep == m)
                {
                    hist[f.sum] = (hist[f.sum] + 1) % MOD;
                }
                else
                {
                    int rem = m - f.dep;
                    long long emptyChoices = rem - nodes[f.u].deg;
                    if (emptyChoices > 0)
                    {
                        hist[f.sum] = (hist[f.sum] + emptyChoices % MOD * fact[rem - 1]) % MOD;
                    }
                }
            }

            if (f.dep == m || f.edge == -1)
            {
                st.pop_back();
                continue;
            }

            int e = f.edge;
            f.edge = nxt[e];
            int v = to[e];
            st.push_back({v, f.dep + 1, nodes[v].head, f.sum + nodes[v].cnt, false});
        }

        long long ans = 0;
        for (int x = 0; x < maxSum; ++x)
        {
            if (hist[x] == 0)
                continue;
            long long exp = base + x + 1; // the problem asks for f(i)^(i+1)
            ans = (ans + modpow(hist[x], exp)) % MOD;
        }

        cout << ans << '\n';
    }

    return 0;
}