#include "base.h"
#include <atcoder/math>
#include <atcoder/mincostflow>
mt19937_64 rng(12);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
ll H, W, bd;
vvll A;
vector<vector<char>> us;
void pl(ll p, ll cur)
{
    if (p == H * W)
    {
        chmin(bd, cur);
        return;
    }
    ll i = p / W, j = p % W;
    pl(p + 1, cur);
    if (us[i][j])
        return;
    if (j + 1 < W && !us[i][j + 1])
    {
        us[i][j] = us[i][j + 1] = 1;
        pl(p + 1, cur + A[i][j] + A[i][j + 1]);
        us[i][j] = us[i][j + 1] = 0;
    }
    if (i + 1 < H && !us[i + 1][j])
    {
        us[i][j] = us[i + 1][j] = 1;
        pl(p + 1, cur + A[i][j] + A[i + 1][j]);
        us[i][j] = us[i + 1][j] = 0;
    }
}
bool domino()
{
    rep(it, 3000)
    {
        H = rnd(1, 3), W = rnd(1, 4);
        A.assign(H, vll(W));
        rep(i, H) rep(j, W) A[i][j] = rnd(-9, 9);
        us.assign(H, vector<char>(W, 0));
        bd = 0;
        pl(0, 0);
        ll C = 100, s = H * W, t = H * W + 1;
        atcoder::mcf_graph<ll, ll> g(H * W + 2);
        ll dx[4] = {0, 0, 1, -1}, dy[4] = {1, -1, 0, 0};
        rep(i, H) rep(j, W)
        {
            if ((i + j) % 2)
            {
                g.add_edge(i * W + j, t, 1, 0);
                continue;
            }
            g.add_edge(s, i * W + j, 1, 0);
            rep(k, 4)
            {
                ll x = i + dx[k], y = j + dy[k];
                if (x < 0 || x >= H || y < 0 || y >= W)
                    continue;
                g.add_edge(i * W + j, x * W + y, 1, A[i][j] + A[x][y] + C);
            }
        }
        ll bs = INF;
        for (auto [f, c] : g.slope(s, t)) chmin(bs, c - f * C);
        if (bs != bd)
            return false;
    }
    return true;
}
int main()
{
    rep(it, 20000)
    {
        ll n = rnd(0, 25), m = rnd(1, 12), a = rnd(0, 30), b = rnd(0, 30);
        ll bt = 0;
        rep(i, n) bt += (a * i + b) % m;
        ll s = atcoder::floor_sum(n, m, a, b);
        if (bt != a * (n - 1) * n / 2 + b * n - m * s)
        {
            cout << "NG floor rem" << endl;
            return 1;
        }
    }
    if (!domino())
    {
        cout << "NG domino" << endl;
        return 1;
    }
    rep(it, 5000)
    {
        ll n = rnd(1, 9), K = rnd(1, 5);
        vvll t(n);
        rep(i, 1, n)
        {
            ll p = it % 3 == 0 ? 0 : rnd(0, i - 1);
            t[i].pub(p);
            t[p].pub(i);
        }
        vvll ds(n, vll(n, -1));
        rep(r, n)
        {
            queue<ll> q;
            ds[r][r] = 0;
            q.push(r);
            while (!q.empty())
            {
                ll v = q.front();
                q.pop();
                for (ll x : t[v])
                    if (ds[r][x] == -1)
                        ds[r][x] = ds[r][v] + 1, q.push(x);
            }
        }
        vll bt(n, -1);
        {
            queue<ll> q;
            bt[0] = 0;
            q.push(0);
            while (!q.empty())
            {
                ll v = q.front();
                q.pop();
                rep(x, n) if (ds[v][x] == K && bt[x] == -1) bt[x] = bt[v] + 1, q.push(x);
            }
        }
        vector<vvll> fr(n, vvll(K));
        vll d0(n, -1);
        queue<array<ll, 4>> q;
        d0[0] = 0;
        q.push({0, 0, -1, 0});
        while (!q.empty())
        {
            auto [v, j, p, c] = q.front();
            q.pop();
            for (ll x : t[v])
            {
                if (x == p)
                    continue;
                ll nj = (j + 1) % K;
                if (nj == 0)
                {
                    if (d0[x] == -1)
                        d0[x] = c + 1, q.push({x, 0, -1, c + 1});
                    continue;
                }
                auto& f = fr[x][nj];
                if (f.size() >= 2 || (f.size() == 1 && f[0] == v))
                    continue;
                f.pub(v);
                q.push({x, nj, v, c + 1});
            }
        }
        rep(v, n)
        {
            ll a = d0[v] == -1 ? -1 : d0[v] / K;
            if (a != bt[v])
            {
                cout << "NG jump" << endl;
                return 1;
            }
        }
    }
    cout << "ok claim fix graph" << lf;
    return 0;
}
