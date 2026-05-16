#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 200005;

vector<int> g[MAXN];

int leafCnt[MAXN];

ll base;
ll best;

void dfs(int v, int p)
{

    bool isLeaf = (p != -1 && g[v].size() == 1);

    leafCnt[v] = isLeaf;

    for (int to : g[v])
    {

        if (to == p)
            continue;

        dfs(to, v);

        leafCnt[v] += leafCnt[to];
    }

    if (p != -1 && (leafCnt[v] & 1))
        base++;
}

void dfs2(int v, int p, ll cur)
{

    bool isLeaf = (p != -1 && g[v].size() == 1);

    if (isLeaf)
        best = min(best, cur);

    for (int to : g[v])
    {

        if (to == p)
            continue;

        ll nxt = cur;

        if (leafCnt[to] & 1)
            nxt--;
        else
            nxt++;

        dfs2(to, v, nxt);
    }
}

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

        for (int i = 1; i <= n; i++)
            g[i].clear();

        for (int i = 0; i < n - 1; i++)
        {

            int u, v;
            cin >> u >> v;

            g[u].push_back(v);
            g[v].push_back(u);
        }

        int leaves = 0;

        for (int i = 1; i <= n; i++)
        {
            if (g[i].size() == 1)
                leaves++;
        }

        int root = 1;

        while (g[root].size() == 1)
            root++;

        base = 0;

        dfs(root, -1);

        if (leaves % 2 == 0)
        {

            cout << base << '\n';
        }
        else
        {

            best = (ll)4e18;

            dfs2(root, -1, 0);

            cout << base + best << '\n';
        }
    }

    return 0;
}