#include <bits/stdc++.h>
using namespace std;

static const int S = 300005;

int n, m, k;
vector<pair<int, int>> vec[S];

int fa[S], hei[S], pt[S], fa2[S];
int top;
int *pot[S * 3], val[S * 3];
long long ans;

int fnd(int x) { return fa[x] == x ? x : fnd(fa[x]); }
int fnd2(int x) { return fa2[x] == x ? x : fa2[x] = fnd2(fa2[x]); }

inline void push(int &x)
{
    pot[++top] = &x;
    val[top] = x;
}
inline void pop()
{
    *pot[top] = val[top];
    --top;
}

inline void merge(int x, int y, int w)
{
    int rx = fnd(x), ry = fnd(y);
    if (rx == ry)
        return;

    int px = pt[rx], py = pt[ry];
    if (px != 0 && py != 0)
    {
        int a = fnd2(px), b = fnd2(py);
        if (a != b)
        {
            ans += w;
            fa2[a] = b;
        }
    }

    if (hei[rx] > hei[ry])
        swap(rx, ry);
    push(hei[ry]);
    hei[ry] = max(hei[ry], hei[rx] + 1);
    push(pt[ry]);
    pt[ry] = max(pt[ry], pt[rx]);
    push(fa[rx]);
    fa[rx] = ry;
}

void doit(int l, int r, int w)
{
    if (l == r)
        return;

    int tp = top;
    int mid = (l + r) >> 1;

    for (int i = r; i >= mid + 1; --i)
        for (auto e : vec[i])
            merge(e.first, e.second, w);

    doit(l, mid, w);
    while (top > tp)
        pop();

    for (int i = l; i <= mid; ++i)
    {
        if (!vec[i].empty() && w == i)
            ++w;
        for (auto e : vec[i])
            merge(e.first, e.second, w);
    }

    doit(mid + 1, r, w);
    while (top > tp)
        pop();
}

void solve()
{
    cin >> n >> m >> k;
    for (int i = 0; i <= m; ++i)
        vec[i].clear();

    for (int i = 1, x, y, w; i <= m; ++i)
    {
        cin >> x >> y >> w;
        vec[w].push_back({x, y});
    }

    vector<int> tmp;
    for (int i = 1, x; i <= k; ++i)
    {
        cin >> x;
        tmp.push_back(x);
    }
    sort(tmp.begin(), tmp.end());
    tmp.erase(unique(tmp.begin(), tmp.end()), tmp.end());
    k = (int)tmp.size();

    for (int i = 1; i <= n; ++i)
        pt[i] = 0;
    for (int i = 0; i < k; ++i)
        pt[tmp[i]] = i + 1;

    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        hei[i] = 1;
    }
    for (int i = 1; i <= k; ++i)
        fa2[i] = i;

    ans = 0;
    top = 0;

    doit(0, m, 0);

    for (int i = 1; i <= k; ++i)
    {
        if (fnd2(i) != fnd2(1))
        {
            cout << -1 << '\n';
            return;
        }
    }
    cout << ans << '\n';
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--)
        solve();
    return 0;
}