#include "base.h"
#include "ds/segtree.h"
#include "graph/tree.h"
mt19937_64 rng(31);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
const ll P = 998244353;
ll up(ll i, ll n, ll d, ll r, const vll &h)
{
    ll b = 0;
    rep(j, n) if (j != i && abs(i - j) <= r && h[j] >= h[i] + d) chmax(b, up(j, n, d, r, h) + 1);
    return b;
}
ll ways(ll i, ll n, ll d, ll r, const vll &h)
{
    ll b = 1;
    rep(j, n) if (j != i && abs(i - j) <= r && h[j] <= h[i] - d) b = (b + ways(j, n, d, r, h)) % P;
    return b;
}
ld best(ll i, ll k, ll tn, const vld &pr, const vll &w)
{
    if (i == tn)
        return k;
    ld b = 0;
    rep(j, (ll)pr.size()) chmax(b, pr[j] * best(i + 1, k + w[j], tn, pr, w) + (1 - pr[j]) * best(i + 1, k, tn, pr, w));
    return b;
}
int main()
{
    rep(it, 1500)
    {
        {
            ll n = rnd(2, 6);
            vvll c(n, vll(n, 0));
            rep(v, n) rep(u, n) if (v != u && rnd(0, 2) > 0) c[v][u] = rnd(1, 3);
            ll want = 0;
            rep(s, 1, 1LL << n)
            {
                if (popcnt(s) < 2)
                    continue;
                vll vs;
                rep(v, n) if (s >> v & 1) vs.pub(v);
                do
                {
                    ll x = 1, k = vs.size();
                    rep(j, k) x = x * c[vs[j]][vs[(j + 1) % k]] % P;
                    want = (want + x) % P;
                } while (next_permutation(vs.begin() + 1, vs.end()));
            }
            vvll dp(1LL << n, vll(n, 0));
            rep(v, n) dp[1LL << v][v] = 1;
            ll ans = 0;
            rep(s, 1, 1LL << n)
            {
                ll st = countr_zero((ull)s);
                rep(v, n)
                {
                    if (dp[s][v] == 0)
                        continue;
                    if (popcnt(s) >= 2)
                        ans = (ans + dp[s][v] * c[v][st]) % P;
                    rep(u, st + 1, n)
                    {
                        if (s >> u & 1)
                            continue;
                        dp[s | 1LL << u][u] = (dp[s | 1LL << u][u] + dp[s][v] * c[v][u]) % P;
                    }
                }
            }
            if (ans != want)
                fail("directed cycles");
        }
        {
            ll n = rnd(1, 8), d = rnd(1, 3), r = rnd(1, 4);
            vll h(n);
            rep(i, n) h[i] = rnd(1, 8);
            vll od(n), dp(n, 0);
            iota(all(od), 0);
            sort(all(od), [&](ll x, ll y) { return h[x] > h[y]; });
            SegTree<M_Max> seg(vll(n, -1));
            ll k = 0;
            for (ll i : od)
            {
                for (; h[od[k]] >= h[i] + d; k++) seg.set(od[k], dp[od[k]]);
                dp[i] = seg.prod(max(0LL, i - r), min(n, i + r + 1)) + 1;
            }
            rep(i, n) if (dp[i] != up(i, n, d, r, h)) fail("move up");
        }
        {
            ll n = rnd(1, 8), d = rnd(1, 3), r = rnd(1, 4);
            vll h(n);
            rep(i, n) h[i] = rnd(1, 8);
            vll od(n), dp(n, 0);
            iota(all(od), 0);
            sort(all(od), [&](ll x, ll y) { return h[x] < h[y]; });
            SegTree<M_Sum> seg(vll(n, 0));
            ll k = 0;
            for (ll i : od)
            {
                for (; h[od[k]] <= h[i] - d; k++) seg.set(od[k], dp[od[k]]);
                dp[i] = (seg.prod(max(0LL, i - r), min(n, i + r + 1)) + 1) % P;
            }
            rep(i, n) if (dp[i] != ways(i, n, d, r, h)) fail("move ways");
        }
        {
            ll n = rnd(1, 6), kc = rnd(1, 3);
            vll c(n);
            rep(i, n) c[i] = rnd(0, kc - 1);
            map<vll, ll> ds;
            queue<vll> que;
            ds[vll(n, -1)] = 0;
            que.push(vll(n, -1));
            while (!que.empty())
            {
                vll u = que.front();
                que.pop();
                rep(l, n) rep(r, l + 1, n + 1) rep(k, kc)
                {
                    vll v = u;
                    rep(i, l, r) v[i] = k;
                    if (!ds.contains(v))
                    {
                        ds[v] = ds[u] + 1;
                        que.push(v);
                    }
                }
            }
            vvll dp(n + 1, vll(n + 1, INF)), ep(n + 1, vll(n + 1, INF));
            rep(len, 1, n + 1) rep(l, n - len + 1)
            {
                ll r = l + len;
                if (len == 1)
                    ep[l][r] = 0;
                else if (c[r - 1] == c[l])
                    ep[l][r] = ep[l][r - 1];
                rep(k, l + 1, r) chmin(ep[l][r], ep[l][k] + dp[k][r]);
                dp[l][r] = ep[l][r] + 1;
                rep(k, l + 1, r) chmin(dp[l][r], dp[l][k] + dp[k][r]);
            }
            if (dp[0][n] != ds[c])
                fail("paint count");
        }
        {
            ll n = rnd(1, 8), q = 6;
            vll a(n), qr(q), qx(q);
            rep(i, n) a[i] = rnd(1, 6);
            rep(j, q) qr[j] = rnd(1, n), qx[j] = rnd(0, 7);
            rep(tp, 2)
            {
                vll b = a, zx = qx;
                if (tp == 1)
                {
                    reverse(all(b));
                    for (ll &x : b) x = -x;
                    for (ll &x : zx) x = -x;
                }
                vll od(q), ans(q), tb;
                iota(all(od), 0);
                sort(all(od), [&](ll x, ll y) { return qr[x] < qr[y]; });
                ll k = 0;
                for (ll j : od)
                {
                    for (; k < qr[j]; k++)
                    {
                        auto it2 = tp == 0 ? upper_bound(all(tb), b[k]) : lower_bound(all(tb), b[k]);
                        if (it2 == tb.end())
                            tb.pub(b[k]);
                        else
                            *it2 = b[k];
                    }
                    ans[j] = upper_bound(all(tb), zx[j]) - tb.begin();
                }
                rep(j, q)
                {
                    ll want = 0;
                    rep(s, 1LL << n)
                    {
                        ll pv = -INF;
                        bool ok = true;
                        rep(i, n)
                        {
                            if (!(s >> i & 1))
                                continue;
                            if (tp == 0 && (i >= qr[j] || a[i] > qx[j] || a[i] < pv))
                                ok = false;
                            if (tp == 1 && (i < n - qr[j] || a[i] < qx[j] || a[i] <= pv))
                                ok = false;
                            pv = a[i];
                        }
                        if (ok)
                            chmax(want, popcnt(s));
                    }
                    if (ans[j] != want)
                        fail(tp == 0 ? "lis same ok" : "lis suffix");
                }
            }
        }
        {
            ll n = rnd(1, 7), kn = rnd(1, 4);
            vll a(n), eu(n - 1), ev(n - 1), ew(n - 1), cw(n, 0);
            rep(v, n) a[v] = rnd(-3, 5);
            vvll g(n);
            rep(i, n - 1)
            {
                eu[i] = rnd(0, i), ev[i] = i + 1, ew[i] = rnd(-2, 3);
                g[eu[i]].pub(ev[i]);
                g[ev[i]].pub(eu[i]);
            }
            Tree t(g, 0);
            rep(i, n - 1) cw[t.par[eu[i]] == ev[i] ? eu[i] : ev[i]] = ew[i];
            vll bs(n + 1, -INF);
            rep(es, 1LL << (n - 1))
            {
                vll dg(n, 0), ld(n);
                iota(all(ld), 0);
                ll val = 0, pc = 0;
                bool ok = true;
                rep(i, n - 1) if (es >> i & 1)
                {
                    dg[eu[i]]++, dg[ev[i]]++;
                    val += ew[i];
                    ll x = ld[eu[i]], y = ld[ev[i]];
                    rep(v, n) if (ld[v] == y) ld[v] = x;
                }
                rep(v, n) if (dg[v] > 2) ok = false;
                if (!ok)
                    continue;
                vll iso;
                rep(v, n)
                {
                    if (dg[v] == 0)
                        iso.pub(v);
                    else
                    {
                        val += a[v];
                        if (ld[v] == v)
                            pc++;
                    }
                }
                rep(is, 1LL << iso.size())
                {
                    ll v2 = val, p2 = pc;
                    rep(j, (ll)iso.size()) if (is >> j & 1) v2 += a[iso[j]], p2++;
                    chmax(bs[p2], v2);
                }
            }
            vector<vvll> dp(n, vvll(kn + 1, vll(4, -INF)));
            rep(v, n) dp[v][0][0] = 0, dp[v][1][1] = a[v];
            ll m = t.ord.size();
            for (ll i = m - 1; i >= 1; i--)
            {
                ll c = t.ord[i], v = t.par[c];
                vvll nx(kn + 1, vll(4, -INF));
                rep(x, kn + 1) rep(s, 4)
                {
                    if (dp[v][x][s] == -INF)
                        continue;
                    rep(y, kn + 1)
                    {
                        ll bc = *maxel(dp[c][y]), oc = max(dp[c][y][1], dp[c][y][2]);
                        if (x + y <= kn && bc != -INF)
                            chmax(nx[x + y][s], dp[v][x][s] + bc);
                        if ((s == 1 || s == 2) && x + y - 1 <= kn && oc != -INF)
                            chmax(nx[x + y - 1][s + 1], dp[v][x][s] + oc + cw[c]);
                    }
                }
                dp[v] = nx;
            }
            ll ans = *maxel(dp[t.ord[0]][kn]);
            if (ans != (kn <= n ? bs[kn] : -INF))
                fail("paths exactly kn");
        }
        if (it < 300)
        {
            ll tn = rnd(1, 4), m = rnd(1, 3);
            vld pr(m);
            vll w(m);
            rep(j, m) pr[j] = rnd(1, 9) / (ld)10, w[j] = rnd(1, 3);
            ll kn = tn * *maxel(w);
            vector<vld> dp(tn + 1, vld(kn + 1, 0));
            rep(k, kn + 1) dp[tn][k] = k;
            for (ll i = tn - 1; i >= 0; i--) rep(k, kn)
            {
                rep(j, m)
                {
                    ld x = pr[j] * dp[i + 1][min(kn, k + w[j])] + (1 - pr[j]) * dp[i + 1][k];
                    chmax(dp[i][k], x);
                }
            }
            if (abs(dp[0][0] - best(0, 0, tn, pr, w)) > 1e-9)
                fail("expected score");
        }
        if (it < 300)
        {
            ll m = rnd(1, 3), kn = rnd(1, 6);
            vld pr(m);
            vll w(m);
            rep(j, m) pr[j] = rnd(1, 9) / (ld)10, w[j] = rnd(1, 3);
            vld dp(kn + 1, 0);
            for (ll k = kn - 1; k >= 0; k--)
            {
                dp[k] = INF;
                rep(j, m) chmin(dp[k], 1 / pr[j] + dp[min(kn, k + w[j])]);
            }
            vld e(kn + 1, 0);
            rep(tt, 3000)
            {
                vld f(kn + 1, 0);
                rep(k, kn)
                {
                    f[k] = INF;
                    rep(j, m) chmin(f[k], 1 + pr[j] * e[min(kn, k + w[j])] + (1 - pr[j]) * e[k]);
                }
                e = f;
            }
            rep(k, kn) if (abs(dp[k] - e[k]) > 1e-6) fail("expected count");
        }
    }
    cout << "OK" << endl;
}
