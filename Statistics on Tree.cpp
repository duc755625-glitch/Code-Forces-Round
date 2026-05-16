#include <bits/stdc++.h>
using namespace std;

using ll = long long;

vector<int> adj[1000010];
int sub[1000010];
int n;
vector<ll> ans;

int dfs_size(int u, int p)
{
    sub[u] = 1;
    for (int v : adj[u])
    {
        if (v != p)
        {
            sub[u] += dfs_size(v, u);
        }
    }
    return sub[u];
}

int find_centroid(int u, int p, int total)
{
    for (int v : adj[u])
    {
        if (v != p && sub[v] > total / 2)
        {
            return find_centroid(v, u, total);
        }
    }
    return u;
}

void dfs_sub(int u, int p)
{
    sub[u] = 1;
    for (int v : adj[u])
    {
        if (v != p)
        {
            dfs_sub(v, u);
            sub[u] += sub[v];
        }
    }
}

void add_contrib(int u, int p, vector<ll> &answer)
{
    // collect child sizes
    map<int, int> freq;
    for (int v : adj[u])
    {
        if (v != p)
        {
            freq[sub[v]]++;
        }
    }
    // pairs from u to one subtree
    for (auto &pr : freq)
    {
        int s = pr.first;
        int cnt = pr.second;
        answer[n - s] += (ll)cnt * s; // wait, no: for each in subtree, one pair (u, leaf in subtree)
        // actually since all in subtree, number is s for each child subtree? Wait, let's follow editorial
    }
    // Better to follow exactly
}

// I need to carefully implement based on description.

// Let's define the full function

void solve()
{
    cin >> n;
    for (int i = 1; i <= n; i++)
        adj[i].clear();
    for (int i = 0; i < n - 1; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    if (n == 1)
    {
        cout << "1\n";
        return;
    }
    dfs_size(1, 0);
    int cent = find_centroid(1, 0, n);
    dfs_sub(cent, 0); // re compute sub with root cent

    ans.assign(n + 1, 0);
    ans[n] = n; // diagonals

    // Now naive contributions for all vertices
    function<void(int, int)> naive_all = [&](int u, int p)
    {
        // collect child subs
        vector<int> childs;
        for (int v : adj[u])
        {
            if (v != p)
            {
                childs.push_back(sub[v]);
                naive_all(v, u);
            }
        }
        // one child
        for (int s : childs)
        {
            ans[n - s] += s;
        }
        // two children
        map<int, int> fr;
        for (int s : childs)
            fr[s]++;
        for (auto &[s1, c1] : fr)
        {
            for (auto &[s2, c2] : fr)
            {
                if (s1 < s2)
                {
                    ans[n - s1 - s2] += (ll)c1 * c2 * s1 * s2; // no
                }
                else if (s1 == s2)
                {
                    // binom
                }
            }
        }
        // Proper way
        // To avoid double, better use sorted or proper loop
    };
    naive_all(cent, 0);

    // This is incomplete, I need to fix the counting.

    // The naive is only at each possible LCA, but since we do for every u as potential LCA, but pairs are counted multiple times? No, the editorial says for every vertex x, add the contributions assuming x is LCA.

    // Yes, because each pair has unique LCA, so it's ok.

    // For two subtrees, the number of pairs is (size1) * (size2), not involving s1*s2 as multiplier.

    // Let's correct.

    // For pairs one endpoint x, other in subtree s_i: there are s_i such pairs, value n - s_i

    // For pairs in two different subtrees s_i and s_j: s_i * s_j pairs, value n - s_i - s_j

    // Yes.

    // So in code:

    // Reset ans to 0, add diagonals separately.

    ans.assign(n + 1, 0LL);
    ans[n] += n;

    function<void(int, int)> contrib = [&](int u, int p)
    {
        vector<int> chsz;
        for (int v : adj[u])
            if (v != p)
            {
                chsz.push_back(sub[v]);
                contrib(v, u);
            }
        // one
        for (int s : chsz)
        {
            ans[n - s] += s;
        }
        // two
        map<int, ll> freqsz; // count of subtrees with size, but since number of pairs s_i * s_j
        for (int s : chsz)
        {
            freqsz[s] += 1; // number of such subtrees? No, for pairs it's sum over pairs of subtrees s_i * s_j where i!=j subtrees
        }
        vector<pair<int, ll>> fs(freqsz.begin(), freqsz.end());
        for (size_t i = 0; i < fs.size(); i++)
        {
            for (size_t j = i; j < fs.size(); j++)
            {
                int s1 = fs[i].first;
                ll c1 = fs[i].second;
                int s2 = fs[j].first;
                ll c2 = fs[j].second;
                ll pairs;
                if (i == j)
                {
                    pairs = c1 * (c1 - 1) / 2 * (ll)s1 * s2; // wait, no: for each pair of different subtrees, number of vertex pairs is s1 * s2
                    // if same size, number of ways to choose two different subtrees is c1 choose 2, each contributes s1 * s1 pairs.
                }
                else
                {
                    pairs = c1 * c2 * (ll)s1 * s2;
                }
                ans[n - s1 - s2] += pairs;
            }
        }
    };
    contrib(cent, 0);

    // Yes, this should be the naive.

    // Now find largest child
    int max_child = -1;
    int A = 0;
    int L = -1;
    for (int v : adj[cent])
    {
        if (sub[v] > A)
        {
            A = sub[v];
            L = v;
        }
    }

    // Subtract the bad naive for L and other
    for (int v : adj[cent])
    {
        if (v != L)
        {
            int b = sub[v];
            // naive added A * b to ans[n - A - b]
            ans[n - A - b] -= (ll)A * b;
        }
    }

    // Now compute f for vertices in L
    vector<int> yy; // f(v) for v in L subtree
    function<void(int, int, int)> compute_f = [&](int u, int p, int max_side)
    {
        // max_side is the max from ancestors
        int cur = max({sub[u], max_side});
        yy.push_back(cur);
        for (int v : adj[u])
        {
            if (v != p)
            {
                int new_side = max(max_side, sub[u] - sub[v]);
                compute_f(v, u, new_side);
            }
        }
    };
    // Start from L child of cent
    // For the root of L which is L, the path from cent to L, when at L, the side at cent is not in L, but for f inside L
    // The editorial says f(v) max sz(v), and sz(p)-sz(c) for ancestors in L
    compute_f(L, cent, 0); // initial max_side 0 at the top of L

    // Similarly for xx g(w) for other branches
    vector<int> xx;
    // For each other child C != L
    function<void(int, int, int, int)> compute_g = [&](int u, int p, int max_side, int cent_comp)
    {
        int cur_max = max({sub[u], max_side, cent_comp});
        xx.push_back(cur_max);
        for (int v : adj[u])
        {
            if (v != p)
            {
                int new_side = max(max_side, sub[u] - sub[v]);
                compute_g(v, u, new_side, cent_comp);
            }
        }
    };
    for (int c : adj[cent])
    {
        if (c == L)
            continue;
        int b = sub[c];
        int cent_comp = n - A - b; // the component with cent and other branches
        compute_g(c, cent, 0, cent_comp);
    }

    // Now count max(y,x) for yy and xx
    sort(yy.begin(), yy.end());
    sort(xx.begin(), xx.end());

    // two pointer or cumulative to count
    vector<ll> bad_ans(n + 1, 0);
    int j = 0; // for xx
    ll cnt_y = 0;
    for (int i = 0; i < (int)yy.size(); ++i)
    { // process in order? Better merge like
        // Use cumulative
    }

    // Better way: since sorted, use two pointers for counting contributions
    int ptr = 0;
    ll prefix_xx = 0; // number of xx processed
    for (int i = 0; i < (int)yy.size(); i++)
    {
        int y = yy[i];
        // add all xx < y to ans[y]
        while (ptr < (int)xx.size() && xx[ptr] < y)
        {
            prefix_xx++;
            ptr++;
        }
        bad_ans[y] += prefix_xx;
        // for this y, if xx >= y, they will be counted at xx
    }
    ptr = 0;
    ll prefix_yy = 0;
    for (int i = 0; i < (int)xx.size(); i++)
    {
        int x = xx[i];
        while (ptr < (int)yy.size() && yy[ptr] <= x)
        { // <= because when x >= y
            prefix_yy++;
            ptr++;
        }
        bad_ans[x] += prefix_yy;
    }

    for (int i = 1; i <= n; i++)
    {
        ans[i] += bad_ans[i];
    }

    for (int i = 1; i <= n; i++)
    {
        cout << ans[i] << (i < n ? " " : "\n");
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin >> t;
    for (int cas = 0; cas < t; cas++)
    {
        solve();
    }
}