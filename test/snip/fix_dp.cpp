#include "base.h"
#include "ds/segtree.h"
#include "ds/lazy_segtree.h"
#include "graph/tree.h"
mt19937_64 rng(77);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cerr << "NG " << s << endl;
    exit(1);
}
const ll P = 998244353;
ll bg;
void go(ll i, ll k, ll n, const vll &b, vll &g)
{
    if (i == n)
    {
        rep(j, k) if (g[j] != 0) return;
        bg = max(bg, k);
        return;
    }
    rep(j, k + 1)
    {
        g[j] += b[i];
        go(i + 1, max(k, j + 1), n, b, g);
        g[j] -= b[i];
    }
}
int main()
{
    rep(it, 3000)
    {
        {
            ll n = rnd(1, 7);
            vll b(n);
            ll tot = 0;
            rep(i, n - 1) b[i] = rnd(-3, 3), tot += b[i];
            b[n - 1] = -tot;
            bg = 0;
            vll g(n + 1, 0);
            go(0, 0, n, b, g);
#include "pattern/bit_dp_3.inc"
            if (ans != bg)
                fail("bit_dp group sum");
        }
        {
            ll n = rnd(1, 5), m = n == 1 ? 0 : rnd(0, 9);
            vvll c(n, vll(n, 0));
            vll ea(m), eb(m);
            rep(i, m)
            {
                ea[i] = rnd(0, n - 1);
                do
                    eb[i] = rnd(0, n - 1);
                while (eb[i] == ea[i]);
                c[ea[i]][eb[i]]++;
                c[eb[i]][ea[i]]++;
            }
            ll e = 0;
            rep(msk, 1, 1LL << m)
            {
                vll dg(n, 0), pr(n);
                iota(all(pr), 0);
                auto fd = [&](ll x) {
                    while (pr[x] != x) x = pr[x];
                    return x;
                };
                rep(i, m) if (msk >> i & 1)
                {
                    dg[ea[i]]++, dg[eb[i]]++;
                    pr[fd(ea[i])] = fd(eb[i]);
                }
                bool ok = true;
                ll rt = -1;
                rep(v, n)
                {
                    if (dg[v] == 0)
                        continue;
                    if (dg[v] != 2)
                        ok = false;
                    if (rt == -1)
                        rt = fd(v);
                    else if (rt != fd(v))
                        ok = false;
                }
                e += ok;
            }
#include "pattern/bit_dp_4.inc"
            if (ans != e % P)
                fail("bit_dp cycles");
        }
        {
            ll n = rnd(1, 9), q = rnd(1, 6);
            vll a(n), qr(q), qx(q);
            rep(i, n) a[i] = rnd(1, 7);
            rep(j, q) qr[j] = rnd(1, n), qx[j] = rnd(0, 8);
#include "src/dp/lis_3.inc"
            rep(j, q)
            {
                vll f(n, 0);
                ll e = 0;
                rep(i, qr[j])
                {
                    if (a[i] > qx[j])
                        continue;
                    f[i] = 1;
                    rep(t, i) if (a[t] < a[i]) f[i] = max(f[i], f[t] + 1);
                    e = max(e, f[i]);
                }
                if (e != ans[j])
                    fail("lis prefix query");
            }
        }
        {
            ll n = rnd(1, 9), r = rnd(1, 4), d = rnd(1, 3);
            vll h(n);
            rep(i, n) h[i] = rnd(1, 8);
            auto go2 = [&](auto &&self, ll i) -> ll {
                ll b = 0;
                rep(j, n) if (j != i && abs(i - j) <= r && h[j] <= h[i] - d) b = max(b, self(self, j) + 1);
                return b;
            };
            ll e = 0;
            rep(i, n) e = max(e, go2(go2, i));
#include "pattern/range_dp_3.inc"
            if (ans != e)
                fail("range_dp two cond");
        }
        {
            ll n = rnd(1, 7), m = rnd(0, 12);
            vvll g(n), rg(n);
            rep(i, m)
            {
                ll x = rnd(0, n - 1), y = rnd(0, n - 1);
                g[x].pub(y);
                rg[y].pub(x);
            }
            vll e(n, 0);
            rep(tt, n + 2) rep(v, n)
            {
                if (e[v] != 0)
                    continue;
                bool lo = false, aw = true;
                for (ll u : g[v])
                {
                    if (e[u] == -1)
                        lo = true;
                    if (e[u] != 1)
                        aw = false;
                }
                if (lo)
                    e[v] = 1;
                else if (aw)
                    e[v] = -1;
            }
#include "pattern/game_3.inc"
            if (res != e)
                fail("game retrograde");
        }
        {
            ll n = rnd(1, 11);
            vvll g(n);
            vll ea, eb;
            rep(i, 1, n)
            {
                ll p = rnd(max(0LL, i - 6), i - 1);
                if (rnd(0, 2) == 0)
                    p = 0;
                g[p].pub(i);
                g[i].pub(p);
                ea.pub(p), eb.pub(i);
            }
            Tree t(g, 0);
            ll e = -1;
            rep(msk, 1, 1LL << n)
            {
                vll dg(n, 0);
                ll ec = 0;
                rep(i, n - 1) if ((msk >> ea[i] & 1) && (msk >> eb[i] & 1)) dg[ea[i]]++, dg[eb[i]]++, ec++;
                if (ec != popcnt(msk) - 1)
                    continue;
                bool ok = true, f4 = false;
                rep(v, n) if (msk >> v & 1)
                {
                    if (dg[v] != 1 && dg[v] != 4)
                        ok = false;
                    if (dg[v] == 4)
                        f4 = true;
                }
                if (ok && f4)
                    e = max(e, popcnt(msk));
            }
#include "pattern/tree_dp_2.inc"
            if (ans != e)
                fail("tree_dp alkane");
        }
        if (it < 600)
        {
            ll tn = rnd(0, 4), kn = rnd(1, 5), m = rnd(1, 3);
            vld pr(m);
            vll w(m);
            rep(j, m) pr[j] = rnd(0, 10) / (ld)10, w[j] = rnd(1, 4);
            auto go3 = [&](auto &&self, ll i, ll k) -> ld {
                if (k >= kn)
                    return 1;
                if (i == tn)
                    return 0;
                ld b = 0;
                rep(j, m) b = max(b, pr[j] * self(self, i + 1, k + w[j]) + (1 - pr[j]) * self(self, i + 1, k));
                return b;
            };
            ld e = go3(go3, 0, 0);
#include "pattern/expect_dp_1.inc"
            if (abs(ans - e) > 1e-9)
                fail("expect_dp choose");
        }
        {
            ll n = rnd(1, 8), kn = rnd(1, 4);
            vvll g(n);
            vll ea, eb, a(n);
            rep(i, n) a[i] = rnd(-3, 9);
            rep(i, 1, n)
            {
                ll p = rnd(0, i - 1);
                g[p].pub(i);
                g[i].pub(p);
                ea.pub(p), eb.pub(i);
            }
            Tree t(g, rnd(0, n - 1));
            ll e = 0;
            rep(msk, 1LL << (n - 1))
            {
                vll dg(n, 0);
                ll ec = 0;
                rep(i, n - 1) if (msk >> i & 1) dg[ea[i]]++, dg[eb[i]]++, ec++;
                bool ok = true;
                ll vc = 0, w = 0;
                vll one;
                rep(v, n)
                {
                    if (dg[v] > 2)
                        ok = false;
                    if (dg[v] >= 1)
                        vc++, w += a[v];
                    else
                        one.pub(a[v]);
                }
                if (!ok || vc - ec > kn)
                    continue;
                sort(rall(one));
                rep(i, min((ll)one.size(), kn - (vc - ec))) if (one[i] > 0) w += one[i];
                e = max(e, w);
            }
#include "pattern/tree_dp_3.inc"
            if (ans != e)
                fail("tree_dp paths");
        }
        if (it < 500)
        {
            ll n = rnd(1, 7);
            string t(n, 'a');
            rep(i, n) t[i] = 'a' + rnd(0, 2);
            auto go4 = [&](auto &&self, const string &x) -> ll {
                if (x.empty())
                    return 1;
                set<string> st;
                rep(i, x.size()) st.insert(x.substr(0, i) + x.substr(i + 1));
                ll c = 0;
                for (auto &y : st) c += self(self, y);
                return c;
            };
            ll e = go4(go4, t);
#include "pattern/bit_dp_5.inc"
            if (ans != e % P)
                fail("bit_dp delete order");
        }
        if (it < 300)
        {
            ll n = rnd(1, 5), cn = rnd(1, 3);
            vll c(n), x(cn);
            rep(i, n) c[i] = rnd(0, cn - 1);
            rep(k, cn) x[k] = rnd(0, 5);
            ll tot = 1;
            rep(i, n) tot *= cn + 1;
            vll ds(tot, INF);
            ds[0] = 0;
            priority_queue<pll, vpll, greater<pll>> pq;
            pq.push({0, 0});
            ll gl = 0;
            for (ll i = n - 1; i >= 0; i--) gl = gl * (cn + 1) + c[i] + 1;
            while (!pq.empty())
            {
                auto [dd, u] = pq.top();
                pq.pop();
                if (dd > ds[u])
                    continue;
                vll cur(n);
                ll z = u;
                rep(i, n) cur[i] = z % (cn + 1), z /= cn + 1;
                rep(l, n) rep(r, l + 1, n + 1) rep(k, cn)
                {
                    vll nc = cur;
                    rep(i, l, r) nc[i] = k + 1;
                    ll v = 0;
                    for (ll i = n - 1; i >= 0; i--) v = v * (cn + 1) + nc[i];
                    ll nd = dd + (r - l) + x[k];
                    if (nd < ds[v])
                        ds[v] = nd, pq.push({nd, v});
                }
            }
            ll e = ds[gl];
#include "pattern/interval_dp_3.inc"
            if (ans != e)
                fail("interval_dp paint");
        }
        if (it < 500)
        {
            ll w = rnd(1, 5), h = rnd(1, 8);
            vll a(1LL << w, 0), rw(h);
            rep(i, h) rw[i] = rnd(0, (1LL << w) - 1), a[rw[i]]++;
#include "pattern/subset_sum_1.inc"
            ll b1 = INF, b2 = INF;
            rep(x, 1LL << w)
            {
                ll z = 0;
                rep(c, w + 1)
                {
                    ll e = 0;
                    rep(i, h) if (popcnt(x ^ rw[i]) == c) e++;
                    if (e != dp[c][x])
                        fail("subset_sum hamming");
                    z += dp[c][x] * min(c, w - c);
                }
                b1 = min(b1, z);
            }
            rep(x, 1LL << w) rep(y, 1LL << h)
            {
                ll z = 0;
                rep(i, h) z += popcnt(rw[i] ^ x ^ ((y >> i & 1) ? (1LL << w) - 1 : 0));
                b2 = min(b2, z);
            }
            if (b1 != b2)
                fail("subset_sum flip");
        }
        {
            ll n = rnd(1, 8), kn = rnd(1, min(n, 4LL)), m = rnd(1, 4);
            vll a(n);
            rep(i, n) a[i] = rnd(0, m - 1);
            ll e = -INF;
            rep(msk, 1LL << (n - 1))
            {
                if (popcnt(msk) != kn - 1)
                    continue;
                ll z = 0;
                set<ll> st;
                rep(i, n)
                {
                    st.insert(a[i]);
                    if (i == n - 1 || (msk >> i & 1))
                        z += st.size(), st.clear();
                }
                e = max(e, z);
            }
#include "pattern/range_dp_4.inc"
            if (ans != e)
                fail("range_dp split distinct");
        }
        {
            ll n = rnd(1, 4), K = rnd(1, 4), W = rnd(0, 70);
            vll w(n), v(n);
            rep(i, n) w[i] = rnd(1, K), v[i] = rnd(0, 9);
            w[0] = K;
            vll bd(W + 1, 0);
            rep(i, n) rep(j, w[i], W + 1) bd[j] = max(bd[j], bd[j - w[i]] + v[i]);
            ll e = bd[W];
#include "pattern/knapsack_3.inc"
            if (ans != e)
                fail("knapsack big");
        }
    }
    cout << "ok snippets fix_dp" << lf;
    return 0;
}
