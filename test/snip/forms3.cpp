#include "graph/dijkstra.h"
mt19937_64 rng(77);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
void t_deque()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 8);
        vll a(n);
        rep(i, n) a[i] = rnd(-5, 9);
#include "pattern/interval_dp_1.inc"
        auto go = [&](auto &&self, ll l, ll r) -> ll
        {
            if (l == r)
                return 0;
            return max(a[l] - self(self, l + 1, r), a[r - 1] - self(self, l, r - 1));
        };
        if (dp[0][n] != go(go, 0, n))
            fail("deque");
    }
}
void t_remove()
{
    rep(it, 3000)
    {
        ll n = rnd(0, 8);
        vvll m(n, vll(n, 0));
        ll den = rnd(1, 3);
        rep(i, n) rep(j, i + 1, n) m[i][j] = m[j][i] = rnd(0, den) == 0 ? 0 : 1;
        auto ok = [&](ll i, ll k) { return m[i][k] == 1; };
#include "pattern/interval_dp_2.inc"
        map<vll, bool> memo;
        auto can = [&](auto &&self, vll v) -> bool
        {
            if (v.empty())
                return true;
            if (memo.count(v))
                return memo[v];
            bool res = false;
            rep(i, (ll)v.size() - 1) if (!res && m[v[i]][v[i + 1]])
            {
                vll w = v;
                w.erase(w.begin() + i, w.begin() + i + 2);
                res = self(self, w);
            }
            return memo[v] = res;
        };
        rep(l, n + 1) rep(r, l, n + 1)
        {
            vll v;
            rep(i, l, r) v.pub(i);
            if ((dp[l][r] != 0) != can(can, v))
                fail("remove pairs");
        }
    }
}
void t_union()
{
    rep(it, 5000)
    {
        ll n = rnd(0, 6), M = 14;
        vpll seg(n);
        vll cov(M + 2, 0);
        rep(i, n)
        {
            ll l = rnd(0, M - 1), r = rnd(l + 1, M);
            seg[i] = {l, r};
            rep(x, l, r) cov[x] = 1;
        }
#include "pattern/interval_union_0.inc"
        rep(x, -1, M + 2)
        {
#include "pattern/interval_union_1.inc"
            bool ex = x >= 0 && x < M && cov[x];
            if (in != ex)
                fail("union point");
            if (in && !(mg[k].first <= x && x < mg[k].second))
                fail("union point k");
        }
    }
    rep(it, 2000)
    {
        ll n = rnd(1, 6);
        vpll seg, cl;
        set<ll> pts;
        rep(i, n)
        {
            ll l = rnd(0, 12), r = rnd(l, 12);
            cl.pub({l, r});
            seg.pub({l, r + 1});
            rep(x, l, r + 1) pts.insert(x);
        }
#include "pattern/interval_union_0.inc"
        ll c = 1;
        vll v(pts.begin(), pts.end());
        rep(i, 1, v.size()) if (v[i] != v[i - 1] + 1) c++;
        if ((ll)mg.size() != c)
            fail("union closed");
    }
}
void t_src()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 8), m = rnd(0, 12), k = rnd(1, 3);
        vvpll g(n + 1);
        vvll D(n, vll(n, INF));
        rep(v, n) D[v][v] = 0;
        rep(i, m)
        {
            ll a = rnd(0, n - 1), b = rnd(0, n - 1), w = rnd(1, 9);
            g[a].pub({b, w});
            g[b].pub({a, w});
            D[a][b] = min(D[a][b], w);
            D[b][a] = min(D[b][a], w);
        }
        rep(x, n) rep(i, n) rep(j, n) D[i][j] = min(D[i][j], D[i][x] + D[x][j]);
        vll st;
        rep(i, k) st.pub(rnd(0, n - 1));
#include "pattern/multi_source_1.inc"
        {
#include "pattern/multi_source_2.inc"
            rep(v, n)
            {
                ll best = INF;
                for (ll s : st) best = min(best, D[s][v]);
                if (best >= INF)
                {
                    if (src[v] != -1)
                        fail("src none");
                    continue;
                }
                if (find(st.begin(), st.end(), src[v]) == st.end() || D[src[v]][v] != best)
                    fail("src");
            }
        }
        if ((ll)d.size() != n + 1)
            fail("src d");
    }
}
void t_namori()
{
    rep(it, 5000)
    {
        ll n = rnd(3, 10);
        vvll g(n);
        set<pll> es;
        rep(v, 1, n)
        {
            ll p = rnd(0, v - 1);
            g[p].pub(v);
            g[v].pub(p);
            es.insert({p, v});
        }
        while (true)
        {
            ll x = rnd(0, n - 1), y = rnd(0, n - 1);
            if (x > y)
                swap(x, y);
            if (x == y || es.count({x, y}))
                continue;
            g[x].pub(y);
            g[y].pub(x);
            es.insert({x, y});
            break;
        }
#include "pattern/namori_0.inc"
#include "pattern/namori_1.inc"
        ll len = cyc.size();
        ll cnt = 0;
        rep(v, n) cnt += on[v];
        if (len != cnt || len < 3)
            fail("namori len");
        rep(i, len)
        {
            ll a = cyc[i], b = cyc[(i + 1) % len];
            if (!on[a] || pos[a] != i || !es.count({min(a, b), max(a, b)}))
                fail("namori order");
        }
        rep(v, n) if (!on[v] && pos[v] != -1) fail("namori pos");
        vvll D(n, vll(n, INF));
        rep(v, n) D[v][v] = 0;
        for (auto [x, y] : es) D[x][y] = D[y][x] = 1;
        rep(x, n) rep(i, n) rep(j, n) D[i][j] = min(D[i][j], D[i][x] + D[x][j]);
        vll dep(n);
        rep(v, n) dep[v] = D[v][root[v]];
        rep(x, n) rep(y, n) if (root[x] != root[y])
        {
            ll k = abs(pos[root[x]] - pos[root[y]]);
            if (D[x][y] != dep[x] + dep[y] + min(k, len - k))
                fail("namori dist");
        }
    }
}
void t_grid()
{
    rep(it, 2000)
    {
        ll h = rnd(1, 5), w = rnd(1, 5);
        vs a(h, string(w, '.'));
        rep(i, h) rep(j, w) a[i][j] = (char)('a' + rnd(0, 25));
#include "pattern/grid_rotate_0.inc"
        vs r1 = rot(a), r2 = rot(r1), r3 = rot(r2);
        rep(i, h) rep(j, w) if (r1[j][h - 1 - i] != a[i][j]) fail("rot cell");
        vs b(w, string(h, '.'));
        rep(i, h) rep(j, w) b[w - 1 - j][i] = a[i][j];
        if (b != r3)
            fail("rot ccw");
        vs c(h, string(w, '.'));
        rep(i, h) rep(j, w) c[h - 1 - i][w - 1 - j] = a[i][j];
        if (c != r2 || rot(r3) != a)
            fail("rot 180");
    }
    rep(it, 2000)
    {
        ll h = rnd(1, 5), w = rnd(1, 6), K = rnd(1, 3);
        vs s(h, string(w, '.'));
        rep(i, h) rep(j, w) if (rnd(0, 3) == 0) s[i][j] = '#';
#include "pattern/grid_run_0.inc"
        rep(i, h) rep(j, w)
        {
            if (s[i][j] == '#')
            {
                if (le[i][j] + ri[i][j] + up[i][j] + dw[i][j] - 3 != -3)
                    fail("run wall");
                continue;
            }
            ll x = j;
            while (x > 0 && s[i][x - 1] == '.') x--;
            if (x != j - le[i][j] + 1)
                fail("run stop");
            bool can = j - K + 1 >= 0;
            if (can)
                rep(y, j - K + 1, j + 1) if (s[i][y] == '#') can = false;
            if (can != (le[i][j] >= K))
                fail("run K");
        }
    }
}
void t_misc()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 7);
        vll l(n), r(n);
        rep(i, n) l[i] = rnd(0, 9), r[i] = rnd(l[i] + 1, 10);
#include "pattern/interval_greedy_0.inc"
        vll pts;
        {
            ll c2 = -INF;
            for (auto [e, s] : iv)
            {
                if (s < c2)
                    continue;
                c2 = e;
                pts.pub(e - 1);
            }
        }
        if ((ll)pts.size() != cnt)
            fail("greedy pts size");
        rep(i, n)
        {
            bool hit = false;
            for (ll p : pts)
                if (l[i] <= p && p < r[i])
                    hit = true;
            if (!hit)
                fail("greedy stab");
        }
        ll best = INF;
        rep(mk, 1LL << 10)
        {
            bool all_hit = true;
            rep(i, n)
            {
                bool hit = false;
                rep(p, l[i], r[i]) if (mk >> p & 1) hit = true;
                if (!hit)
                    all_hit = false;
            }
            if (all_hit)
                best = min(best, (ll)popcnt(mk));
        }
        if (best != cnt)
            fail("greedy min points");
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 9), m = 0;
        vll has(n + 2, 0);
        set<ll> in;
        rep(q, n)
        {
            ll x = rnd(0, 12);
            in.insert(x);
            if (x <= n)
                has[x] = 1;
            while (has[m]) m++;
            ll b = 0;
            while (in.count(b)) b++;
            if (m != b)
                fail("mex insert only");
        }
    }
    rep(a, 1, 13) rep(b, 1, 13) rep(N, 0, 60)
    {
        ll c = 0;
        rep(x, 1, N + 1) if (x % a == 0 || x % b == 0) c++;
        if (c != N / a + N / b - N / lcm(a, b))
            fail("a or b multiples");
    }
    rep(it, 3000)
    {
#include "pattern/linked_list_0.inc"
        vll v;
        rep(q, 10)
        {
            ll y = 100 + q;
            if (v.empty() || rnd(0, 3) == 0)
            {
                ins(H, y);
                v.insert(v.begin(), y);
                continue;
            }
            ll i = rnd(0, (ll)v.size() - 1), x = v[i];
            if (rnd(0, 1))
            {
                ins(pv[x], y);
                v.insert(v.begin() + i, y);
            }
            else
            {
                ins(x, y);
                v.insert(v.begin() + i + 1, y);
            }
        }
        vll got;
        for (ll x = nx[H]; x != T; x = nx[x]) got.pub(x);
        if (got != v)
            fail("ins before");
    }
    rep(it, 2000)
    {
        ll n = 1000000000;
        map<ll, ll> cnt;
#include "pattern/interval_set_1.inc"
        vpll segs;
        rep(q, 8)
        {
            ll l = rnd(0, 30), r = rnd(l + 1, 31);
            paint(l, r, 1);
            segs.pub({l, r});
            ll c = 0;
            rep(x, 0, 31)
            {
                bool f = false;
                for (auto [a, b] : segs)
                    if (a <= x && x < b)
                        f = true;
                c += f;
            }
            if (cnt[1] != c)
                fail("covered length");
        }
    }
}
int main()
{
    t_deque();
    t_remove();
    t_union();
    t_src();
    t_namori();
    t_grid();
    t_misc();
    cout << "ok snippets forms3" << lf;
    return 0;
}
