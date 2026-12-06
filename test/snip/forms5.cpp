#include "dp/lis.h"
#include "ds/bit.h"
#include "ds/cumsum2d.h"
#include "graph/dijkstra.h"
#include "graph/doubling.h"
#include "graph/lowlink.h"
#include "graph/maxflow.h"
#include "graph/topo.h"
#include "graph/uf.h"
#include "graph/wuf.h"
#include "math/comb.h"
#include "math/divs.h"
#include "math/extgcd.h"
#include "math/matrix.h"
#include "math/prime.h"
#include "misc/rle.h"
#include "string/rhash.h"
#include "string/trie.h"
mt19937_64 rng(53);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
void t_eid()
{
    rep(it, 5000)
    {
        ll n = rnd(1, 7), m = rnd(0, 10), s = rnd(0, n - 1);
        vll a(m), b(m), c(m);
        vvpll g(n);
        rep(i, m)
        {
            a[i] = rnd(0, n - 1), b[i] = rnd(0, n - 1), c[i] = rnd(0, 4);
            g[a[i]].pub({b[i], c[i]});
            g[b[i]].pub({a[i], c[i]});
        }
        auto [d, prev] = dijkstra_prev(g, s);
#include "src/graph/dijkstra_3.inc"
        set<ll> used;
        for (ll v = 0; v < n; v++)
        {
            if (v == s || d[v] == INF)
            {
                if (eid[v] != -1)
                    fail("eid none");
                continue;
            }
            ll i = eid[v];
            if (i == -1)
                fail("eid missing");
            ll u = a[i] ^ b[i] ^ v;
            if ((a[i] != v && b[i] != v) || u != prev[v] || d[u] + c[i] != d[v])
                fail("eid edge");
            if (!used.insert(i).second)
                fail("eid dup");
        }
    }
}
void t_jsum()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 8), K = rnd(0, 40);
        vll to(n), a(n);
        rep(v, n) to[v] = rnd(0, n - 1), a[v] = rnd(-5, 9);
#include "src/graph/doubling_3.inc"
        for (ll v = 0; v < n; v++)
            for (ll k = 0; k <= K; k++)
            {
                ll x = v, ex = 0;
                rep(j, k) ex += a[x], x = to[x];
                if (jsum(v, k) != ex)
                    fail("jsum");
            }
    }
    rep(it, 2000)
    {
        ll n = rnd(1, 8), K = rnd(0, 60);
        vll to(n), a(n);
        rep(v, n) a[v] = rnd(0, 20), to[v] = (v + a[v]) % n;
#include "src/graph/doubling_3.inc"
        ll x = 0;
        rep(j, K) x += a[x % n];
        if (jsum(0, K) != x)
            fail("candies");
    }
}
void t_bridge()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 7), m = rnd(0, 9);
        vpll es(m);
        vvll g(n);
        rep(i, m)
        {
            es[i] = {rnd(0, n - 1), rnd(0, n - 1)};
            g[es[i].first].pub(es[i].second);
            g[es[i].second].pub(es[i].first);
        }
        auto reach = [&](ll ban)
        {
            vvll rc(n, vll(n, 0));
            rep(v, n) rc[v][v] = 1;
            rep(i, m) if (i != ban) rc[es[i].first][es[i].second] = rc[es[i].second][es[i].first] = 1;
            rep(k, n) rep(i, n) rep(j, n) if (rc[i][k] && rc[k][j]) rc[i][j] = 1;
            return rc;
        };
        vvll base = reach(-1);
        vector<vvll> rs(m);
        rep(i, m) rs[i] = reach(i);
        LowLink lk(g);
        UF uf(n);
        for (ll i = 0; i < m; i++)
        {
            ll a = es[i].first, b = es[i].second;
#include "src/graph/lowlink_1.inc"
            bool ex = !rs[i][a][b];
            if (f != ex)
                fail("bridge lookup");
            if (!f)
                uf.unite(a, b);
        }
        rep(u, n) rep(v, n)
        {
            bool ex = base[u][v];
            rep(i, m) if (!rs[i][u][v]) ex = false;
            if (uf.same(u, v) != ex)
                fail("two edge connected");
        }
    }
}
void t_xuf()
{
    {
        ll n = 3, x = 0, y = 1, w = 5;
#include "src/graph/wuf_2.inc"
        if (!ok || !f || d != 5 || (uf.weight(0) ^ uf.weight(1)) != 5 || uf.same(0, 2))
            fail("xuf usage");
        if (!uf.unite(1, 0, 5) || uf.unite(0, 1, 4))
            fail("xuf usage 2");
        WUF wu(2);
        if (!wu.unite(0, 1, 1) || wu.unite(1, 0, 1))
            fail("wuf differ claim");
        XUF xu(2);
        if (!xu.unite(0, 1, 1) || !xu.unite(1, 0, 1))
            fail("xuf differ claim");
    }
    rep(it, 1500)
    {
        ll n = rnd(1, 4), q = rnd(0, 7);
        XUF uf(n);
        vector<array<ll, 3>> cs;
        rep(i, q)
        {
            ll x = rnd(0, n - 1), y = rnd(0, n - 1), w = rnd(0, 7);
            if (uf.unite(x, y, w))
                cs.pub({x, y, w});
        }
#include "src/graph/wuf_3.inc"
        ll best = INF;
        vll cur(n);
        rep(s, 1LL << (3 * n))
        {
            ll tot = 0;
            rep(i, n) cur[i] = s >> (3 * i) & 7, tot += cur[i];
            bool good = true;
            for (auto [x, y, w] : cs)
                if ((cur[x] ^ cur[y]) != w)
                    good = false;
            if (good)
                best = min(best, tot);
        }
        ll tot = 0;
        rep(v, n)
        {
            if (val[v] < 0)
                fail("xuf val negative");
            tot += val[v];
        }
        for (auto [x, y, w] : cs)
            if ((val[x] ^ val[y]) != w)
                fail("xuf val");
        if (tot != best)
            fail("xuf min");
    }
}
void t_vcap()
{
    rep(it, 3000)
    {
        ll n = rnd(2, 4), m = rnd(0, 5), s = 0, t = n - 1;
        vll cap(n), a(m), b(m), c(m);
        rep(v, n) cap[v] = rnd(0, 5);
        rep(i, m) a[i] = rnd(0, n - 1), b[i] = rnd(0, n - 1), c[i] = rnd(0, 5);
#include "src/graph/maxflow_2.inc"
        ll best = INF;
        rep(mk, 1LL << (n + m))
        {
            ll cost = 0;
            rep(v, n) if (mk >> v & 1) cost += cap[v];
            rep(i, m) if (mk >> (n + i) & 1) cost += c[i];
            vll vis(n, 0);
            if (!(mk >> s & 1))
                vis[s] = 1;
            rep(k, n) rep(i, m) if (!(mk >> (n + i) & 1) && vis[a[i]] && !(mk >> b[i] & 1)) vis[b[i]] = 1;
            if (!vis[t])
                best = min(best, cost);
        }
        if (f != best)
            fail("vertex cap");
    }
    rep(it, 3000)
    {
        ll n = rnd(2, 6), s = 0, t = n - 1;
        vll cap(n), a, b, c;
        rep(v, n) cap[v] = rnd(1, 6);
        cap[s] = cap[t] = INF;
        for (ll u = 0; u < n; u++)
            for (ll v = u + 1; v < n; v++)
                if (!(u == s && v == t) && rnd(0, 2) == 0)
                {
                    a.pub(u), b.pub(v), c.pub(INF);
                    a.pub(v), b.pub(u), c.pub(INF);
                }
        ll m = a.size();
#include "src/graph/maxflow_2.inc"
        vll ct = mf.cut(s);
        auto sep = [&](ll mk) -> bool
        {
            vll vis(n, 0);
            vis[s] = 1;
            rep(k, n) rep(i, m) if (vis[a[i]] && !(mk >> b[i] & 1)) vis[b[i]] = 1;
            return !vis[t];
        };
        auto cost = [&](ll mk) -> ll
        {
            ll r = 0;
            rep(v, n) if (mk >> v & 1) r += cap[v];
            return r;
        };
        ll best = INF;
        rep(mk, 1LL << n)
        {
            if ((mk >> s & 1) || (mk >> t & 1))
                continue;
            if (sep(mk))
                best = min(best, cost(mk));
        }
        if (f != best)
            fail("vertex cut");
        ll mk = 0;
        rep(v, n) if (ct[v] == 1 && ct[v + n] == 0) mk |= 1LL << v;
        if ((mk >> s & 1) || (mk >> t & 1) || cost(mk) != f || !sep(mk))
            fail("vertex cut set");
    }
}
void t_affine()
{
    rep(it, 2000)
    {
        const ll P = 998244353;
        ll c = rnd(0, P - 1), d = rnd(0, P - 1), x0 = rnd(0, P - 1), k = rnd(0, 30);
#include "src/math/matrix_2.inc"
        ll x = x0;
        rep(i, k) x = (c * x + d) % P;
        if (res[0][0] != x)
            fail("affine");
    }
}
void t_lis()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 9);
        vll a(n);
        rep(i, n) a[i] = rnd(1, 6);
        vll len = lis(a);
#include "src/dp/lis_1.inc"
#include "src/dp/lis_2.inc"
        vll use(n, 0), use2(n, 0);
        ll best = 0, best2 = 0;
        rep(mk, 1, 1LL << n)
        {
            ll last = -INF, cnt = 0;
            bool st = true, wk = true;
            rep(i, n) if (mk >> i & 1)
            {
                if (a[i] <= last)
                    st = false;
                if (a[i] < last)
                    wk = false;
                last = a[i];
                cnt++;
            }
            if (st)
            {
                best = max(best, cnt);
                rep(i, n) if (mk >> i & 1) use[i] = max(use[i], cnt);
            }
            if (wk)
                best2 = max(best2, cnt);
        }
        rep(i, n) if (len[i] + r[i] - 1 != use[i]) fail("lis through");
        if ((ll)idx.size() != best)
            fail("lis restore size");
        rep(j, (ll)idx.size() - 1) if (idx[j] >= idx[j + 1] || a[idx[j]] >= a[idx[j + 1]]) fail("lis restore");
        {
            vll ln = lis(a, false);
            ll cu = *max_element(ln.begin(), ln.end());
            vll ix;
            for (ll i = n - 1; i >= 0; i--)
                if (ln[i] == cu && (ix.empty() || a[i] <= a[ix.back()]))
                {
                    ix.pub(i);
                    cu--;
                }
            reverse(ix.begin(), ix.end());
            if ((ll)ix.size() != best2)
                fail("lis weak restore size");
            rep(j, (ll)ix.size() - 1) if (ix[j] >= ix[j + 1] || a[ix[j]] > a[ix[j + 1]]) fail("lis weak restore");
        }
        {
            vpll ps(n);
            rep(i, n) ps[i] = {rnd(1, 4), rnd(1, 4)};
            sort(ps.begin(), ps.end());
            vll h(n);
            rep(i, n) h[i] = ps[i].second;
            vll l2 = lis(h, false);
            ll got = *max_element(l2.begin(), l2.end());
            ll bs = 0;
            rep(mk, 1, 1LL << n)
            {
                bool good = true;
                rep(i, n) rep(j, n) if ((mk >> i & 1) && (mk >> j & 1))
                {
                    auto [w1, h1] = ps[i];
                    auto [w2, h2] = ps[j];
                    if (!((w1 <= w2 && h1 <= h2) || (w2 <= w1 && h2 <= h1)))
                        good = false;
                }
                if (good)
                    bs = max(bs, (ll)__builtin_popcountll(mk));
            }
            if (got != bs)
                fail("lis two conditions weak");
        }
    }
}
void t_rhash()
{
    rep(it, 1500)
    {
        ll n = rnd(1, 10);
        string s(n, 'a');
        rep(i, n) s[i] = 'a' + rnd(0, 1);
        RHash rh(s);
        for (ll i = 0; i < n; i++)
            for (ll j = 0; j < n; j++)
            {
#include "src/string/rhash_2.inc"
                ll ex = 0;
                while (i + ex < n && j + ex < n && s[i + ex] == s[j + ex]) ex++;
                if (ok != ex)
                    fail("lcp");
            }
        string t(s.rbegin(), s.rend());
        RHash rt(t);
        for (ll l = 0; l < n; l++)
            for (ll r = l + 1; r <= n; r++)
            {
                string u = s.substr(l, r - l), v = u;
                reverse(v.begin(), v.end());
                if ((rh.get(l, r) == rt.get(n - r, n - l)) != (u == v))
                    fail("palindrome");
            }
    }
}
void t_topo()
{
    rep(it, 5000)
    {
        ll n = rnd(1, 7), m = rnd(0, 10);
        vvll g(n), rg(n), rc(n, vll(n, 0));
        rep(i, m)
        {
            ll a = rnd(0, n - 1), b = rnd(0, n - 1);
            g[a].pub(b);
            rg[b].pub(a);
            rc[a][b] = 1;
        }
        rep(k, n) rep(i, n) rep(j, n) if (rc[i][k] && rc[k][j]) rc[i][j] = 1;
        vll of = topo_sort(g), ob = topo_sort(rg);
        vll inf(n, 0), inb(n, 0);
        for (ll v : of) inf[v] = 1;
        for (ll v : ob) inb[v] = 1;
        ll cnt = 0;
        rep(v, n)
        {
            bool to = false, from = false;
            rep(u, n) if (rc[u][u])
            {
                if (u == v || rc[v][u])
                    to = true;
                if (u == v || rc[u][v])
                    from = true;
            }
            if (to == (bool)inb[v])
                fail("topo reverse");
            if (from == (bool)inf[v])
                fail("topo forward");
            cnt += to;
        }
        if (n - (ll)ob.size() != cnt)
            fail("endless walk");
    }
}
void t_math()
{
    auto core = [&](ll x)
    {
        ll r = 1;
        for (auto [p, e] : factorize(x))
            if (e % 2)
                r *= p;
        return r;
    };
    for (ll a = 0; a <= 150; a++)
        for (ll b = 0; b <= 150; b++)
        {
            ll pr = a * b, q = 0;
            while ((q + 1) * (q + 1) <= pr) q++;
            bool ex = q * q == pr;
            bool got = a == 0 || b == 0 || core(a) == core(b);
            if (ex != got)
                fail("square pair");
        }
    for (ll A = -6; A <= 6; A++)
        for (ll M = 1; M <= 5; M++)
            for (ll L = -9; L <= 9; L++)
                for (ll R = L; R <= 9; R++)
                {
                    ll ex = 0;
                    for (ll x = L; x <= R; x++)
                        if (((x - A) % M + M) % M == 0)
                            ex++;
                    if (floor_div(R - A, M) - ceil_div(L - A, M) + 1 != ex)
                        fail("count in range");
                }
    for (ll x = -20; x <= 20; x++)
        for (ll m = 1; m <= 6; m++)
        {
            ll up = x, dn = x;
            while (((up % m) + m) % m != 0) up++;
            while (((dn % m) + m) % m != 0) dn--;
            if (ceil_div(x, m) * m != up || floor_div(x, m) * m != dn)
                fail("nearest multiple");
            ll r = ((x % m) + m) % m;
            if (r < 0 || r >= m || (x - r) % m != 0)
                fail("nonneg remainder");
        }
    for (ll a = -8; a <= 8; a++)
        for (ll b = -8; b <= 8; b++)
            for (ll c = -10; c <= 10; c++)
            {
                if (b == 0)
                    continue;
                ll ex = -1;
                for (ll x = 0; x < abs(b); x++)
                    if ((c - a * x) % b == 0)
                    {
                        ex = x;
                        break;
                    }
                ll x = lin_cong(a, c, abs(b));
                if (x != ex)
                    fail("min nonneg x");
                if (x != -1)
                {
                    ll y = (c - a * x) / b;
                    if (a * x + b * y != c)
                        fail("min nonneg x, y");
                }
            }
    for (ll X = -9; X <= 9; X++)
        for (ll Y = -9; Y <= 9; Y++)
        {
            if (X == 0 && Y == 0)
                continue;
            auto [g, x, y] = ext_gcd(X, Y);
            if (2 % g != 0)
                continue;
            ll B = x * 2 / g, A = -y * 2 / g;
            if (X * B - Y * A != 2)
                fail("area one");
        }
    for (ll n = 1; n <= 300; n++)
    {
        ll s = 0, ex = 0, md = 0;
        for (ll l = 1, r; l <= n; l = r + 1)
        {
            ll q = n / l;
            r = n / q;
            s += q * ((l + r) * (r - l + 1) / 2);
        }
        for (ll i = 1; i <= n; i++) ex += i * (n / i), md += n % i;
        if (s != ex || n * n - s != md)
            fail("sum of i * (n / i)");
    }
    rep(it, 12)
    {
        const ll P = 998244353;
        ll n = it < 6 ? rnd(1, 3000000) : rnd(3000000000000LL, 3000000300000LL), s = 0;
        for (ll l = 1, r; l <= n; l = r + 1)
        {
            ll q = n / l;
            r = n / q;
            s = (s + q % P * (ll)((__int128)(l + r) * (r - l + 1) / 2 % P)) % P;
        }
        if (it < 6)
        {
            ll ex = 0;
            for (ll i = 1; i <= n; i++) ex = (ex + i % P * ((n / i) % P)) % P;
            if (s != ex)
                fail("sum of i * (n / i) mod");
        }
        else
        {
            ll ex = 0, lim = 2000000;
            for (ll i = 1; i <= lim; i++) ex = (ex + i % P * ((n / i) % P)) % P;
            for (ll q = 1; q <= n / (lim + 1); q++)
            {
                ll lo = max(lim + 1, n / (q + 1) + 1), hi = n / q;
                if (lo > hi)
                    continue;
                ll cnt = (hi - lo + 1) % P, sm = ((lo + hi) % P) * cnt % P * ((P + 1) / 2) % P;
                ex = (ex + q % P * sm) % P;
            }
            if (s != ex)
                fail("sum of i * (n / i) mod big");
        }
    }
    Comb cb(60);
    for (ll i = 1; i <= 60; i++)
        if (cb.fact[i - 1] * cb.ifact[i] % cb.mod * i % cb.mod != 1)
            fail("inverse of i");
}
void t_ds()
{
    rep(it, 1500)
    {
        ll n = rnd(1, 8);
        vll a(n);
        rep(i, n) a[i] = rnd(-5, 5);
        vll cur = a;
        BIT bit(n + 1);
        rep(q, 10)
        {
            ll l = rnd(1, n), r = rnd(l, n), x = rnd(-5, 5);
            bit.add(l - 1, x);
            bit.add(r, -x);
            for (ll p = l; p <= r; p++) cur[p - 1] += x;
            ll p = rnd(1, n);
            if (a[p - 1] + bit.pre(p) != cur[p - 1])
                fail("bit one indexed");
        }
    }
    rep(it, 1500)
    {
        ll h = rnd(1, 5), w = rnd(1, 5);
        vvll a(h, vll(w)), b(h + 1, vll(w + 1, 0));
        rep(x, h) rep(y, w) a[x][y] = rnd(-5, 5), b[x + 1][y + 1] = a[x][y];
        CumSum2D cs(a), cb(b);
        ll i = rnd(0, h - 1), j = rnd(0, w - 1), d = rnd(0, 6);
        ll ex = 0;
        rep(x, h) rep(y, w) if (abs(x - i) <= d && abs(y - j) <= d) ex += a[x][y];
        if (cs.prod(max(0LL, i - d), max(0LL, j - d), min(h, i + d + 1), min(w, j + d + 1)) != ex)
            fail("cumsum2d clamp");
        ll r1 = rnd(1, h), r2 = rnd(r1, h), c1 = rnd(1, w), c2 = rnd(c1, w);
        ll ex2 = 0;
        for (ll x = r1; x <= r2; x++)
            for (ll y = c1; y <= c2; y++) ex2 += b[x][y];
        if (cb.prod(r1, c1, r2 + 1, c2 + 1) != ex2)
            fail("cumsum2d one indexed");
    }
    rep(it, 1500)
    {
        ll n = rnd(0, 10);
        string s(n, 'a');
        rep(i, n) s[i] = 'a' + rnd(0, 2);
        auto r = rle(s);
        ll pos = 0;
        for (auto [c, len] : r)
        {
            rep(k, len) if (s[pos + k] != c) fail("rle pos");
            if (pos > 0 && s[pos - 1] == c)
                fail("rle pos start");
            pos += len;
        }
        if (pos != n)
            fail("rle pos end");
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 6);
        vs s(n);
        Trie tr;
        auto gen = [&](ll lo, ll hi)
        {
            ll len = rnd(lo, hi);
            string x(len, 'a');
            rep(i, len) x[i] = 'a' + rnd(0, 1);
            return x;
        };
        rep(i, n)
        {
            s[i] = gen(1, 4);
            tr.add(s[i]);
        }
        string t = gen(0, 5);
        ll v = 0, c = 0;
        for (char ch : t)
        {
            ll u = tr.nx[v][ch - tr.base];
            if (u == -1)
                break;
            c += tr.fin[u];
            v = u;
        }
        ll ex = 0;
        rep(i, n) if (s[i].size() <= t.size() && t.compare(0, s[i].size(), s[i]) == 0) ex++;
        if (c != ex)
            fail("trie prefixes of t");
        ll w = tr.find(t);
        bool has = w != -1 && tr.fin[w] > 0;
        if (has != (count(s.begin(), s.end(), t) > 0))
            fail("trie exact");
    }
}
int main()
{
    t_eid();
    t_jsum();
    t_bridge();
    t_xuf();
    t_vcap();
    t_affine();
    t_lis();
    t_rhash();
    t_topo();
    t_math();
    t_ds();
    cout << "ok forms5" << lf;
    return 0;
}
