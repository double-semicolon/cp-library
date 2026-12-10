#include "ds/bit.h"
#include "ds/lazy_segtree.h"
#include "ds/segtree.h"
#include "graph/uf.h"
mt19937_64 rng(4242);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
const ll P = 998244353;
int main()
{
    rep(it, 1500)
    {
        ll n = rnd(1, 9);
        vll s(n);
        rep(i, n) s[i] = rnd(0, 2);
        auto mk = [&](ll c)
        {
            array<array<ll, 2>, 2> m{};
            rep(a, 2) rep(b, 2) m[a][b] = (c == 2 || c == b) && !(a && b);
            return m;
        };
        vector<array<array<ll, 2>, 2>> v(n);
        rep(i, n) v[i] = mk(s[i]);
#include "pattern/seg_monoid_1.inc"
        rep(q, 8)
        {
            ll p = rnd(0, n - 1);
            s[p] = rnd(0, 2);
            seg.set(p, mk(s[p]));
            auto g = seg.all_prod();
            ll x = (g[0][0] + g[0][1]) % P, y = 0;
            rep(b, 1LL << n)
            {
                bool f = true;
                rep(i, n)
                {
                    ll c = b >> i & 1;
                    if (s[i] != 2 && s[i] != c)
                        f = false;
                    if (i && c && (b >> (i - 1) & 1))
                        f = false;
                }
                y += f;
            }
            if (x != y)
                fail("seg mat");
        }
    }
    rep(it, 1500)
    {
        const ll K = 3;
        ll n = rnd(1, 8);
        vvll w(3, vll(n));
        rep(i, 3) rep(j, n) w[i][j] = rnd(0, 3) == 0;
        auto mk = [&](ll j)
        {
            array<array<ll, K>, K> m;
            rep(a, K) rep(b, K)
            {
                bool f = true;
                rep(i, min(a, b), max(a, b) + 1) if (w[i][j]) f = false;
                m[a][b] = f ? 1 + abs(a - b) : INF;
            }
            return m;
        };
        vector<array<array<ll, K>, K>> v(n);
        rep(j, n) v[j] = mk(j);
#include "pattern/seg_monoid_2.inc"
        rep(q, 8)
        {
            ll pi = rnd(0, 2), pj = rnd(0, n - 1);
            w[pi][pj] ^= 1;
            seg.set(pj, mk(pj));
            ll d = seg.all_prod()[0][2];
            ll x = d >= INF ? -1 : d - 1;
            vvll ds(3, vll(n, -1));
            queue<pll> que;
            if (!w[0][0])
                ds[0][0] = 0, que.push({0, 0});
            while (!que.empty())
            {
                auto [ci, cj] = que.front();
                que.pop();
                ll di[4] = {1, -1, 0, 0}, dj[4] = {0, 0, 1, -1};
                rep(k, 4)
                {
                    ll ni = ci + di[k], nj = cj + dj[k];
                    if (ni < 0 || ni >= 3 || nj < 0 || nj >= n || w[ni][nj] || ds[ni][nj] != -1)
                        continue;
                    ds[ni][nj] = ds[ci][cj] + 1;
                    que.push({ni, nj});
                }
            }
            if (x != ds[2][n - 1])
                fail("seg minplus");
        }
    }
    rep(it, 3000)
    {
        vll cur;
        ll nv = 0;
#include "pattern/linked_list_0.inc"
#include "pattern/linked_list_2.inc"
        rep(q, 25)
        {
            ll t = rnd(0, 3);
            if (t <= 1 || cur.size() < 2)
            {
                ll y = nv++;
                if (cur.empty() || rnd(0, 4) == 0)
                {
                    ins(H, y);
                    cur.insert(cur.begin(), y);
                }
                else
                {
                    ll k = rnd(0, (ll)cur.size() - 1);
                    ins(cur[k], y);
                    cur.insert(cur.begin() + k + 1, y);
                }
            }
            else if (t == 2)
            {
                ll k = rnd(0, (ll)cur.size() - 1);
                del(cur[k]);
                cur.erase(cur.begin() + k);
            }
            else
            {
                ll i = rnd(0, (ll)cur.size() - 1), j = rnd(0, (ll)cur.size() - 2);
                if (j >= i)
                    j++;
                vll r = era(cur[i], cur[j]);
                ll lo = min(i, j), hi = max(i, j);
                vll b(cur.begin() + lo + 1, cur.begin() + hi);
                if (r != b)
                    fail("era ret");
                cur.erase(cur.begin() + lo + 1, cur.begin() + hi);
            }
            vll now;
            for (ll x = nx[H]; x != T; x = nx[x]) now.pub(x);
            if (now != cur)
                fail("era list");
            vll bk;
            for (ll x = pv[T]; x != H; x = pv[x]) bk.pub(x);
            reverse(all(bk));
            if (bk != cur)
                fail("era back");
        }
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 10);
        vll p(n);
        rep(i, n) p[i] = rnd(1, i + 1);
#include "pattern/linked_list_3.inc"
        vll b;
        rep(i, n) b.insert(b.begin() + (p[i] - 1), i);
        if (res != b)
            fail("insert kth");
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 9);
        vll a(n);
        rep(i, n) a[i] = rnd(0, 12);
        vll b = a;
#include "src/ds/lazy_segtree_3.inc"
        rep(q, 12)
        {
            ll l = rnd(0, n - 1), r = rnd(l + 1, n), k = rnd(1, 6);
            ll y = 0;
            rep(i, l, r)
            {
                ll d = min(b[i], k);
                y += d;
                b[i] -= d;
            }
            if (take(l, r, k) != y)
                fail("take stock");
        }
    }
    rep(it, 3000)
    {
        ll n = rnd(2, 8), m = 0;
        vector<set<ll>> adj(n);
        vpll es;
        rep(i, n) rep(j, i + 1, n) if (rnd(0, 2) == 0)
        {
            adj[i].insert(j);
            adj[j].insert(i);
            es.pub({i, j});
            m++;
        }
        UF uf(n);
        vll cur(n), gr(n);
        rep(i, n) cur[i] = gr[i] = i;
#include "pattern/merge_small_2.inc"
        rep(q, 10)
        {
            ll x = rnd(0, n - 1), y = rnd(0, n - 1);
            ll a = cur[uf.root(x)], b = cur[uf.root(y)]; if (a != b) { ll c = mrg(a, b); uf.unite(x, y); cur[uf.root(x)] = c; }
            ll gx = gr[x], gy = gr[y];
            rep(i, n) if (gr[i] == gy) gr[i] = gx;
            set<pll> st;
            for (auto [i, j] : es)
                if (gr[i] != gr[j])
                    st.insert({min(gr[i], gr[j]), max(gr[i], gr[j])});
            if (m != (ll)st.size())
                fail("contract m");
            ll tot = 0;
            rep(i, n) tot += adj[i].size();
            if (tot != 2 * m)
                fail("contract deg");
            for (auto [i, j] : es)
                if (gr[i] != gr[j])
                {
                    ll ci = cur[uf.root(i)], cj = cur[uf.root(j)];
                    if (!adj[ci].count(cj) || !adj[cj].count(ci))
                        fail("contract adj");
                }
        }
    }
    rep(it, 400)
    {
        ll sn = rnd(1, 3), L = rnd(0, 6);
        vector<string> s(sn);
        for (auto &t : s)
        {
            ll len = rnd(1, 3);
            rep(i, len) t += char('a' + rnd(0, 2));
        }
#include "pattern/str_contain_dp_0.inc"
        vll d0(m);
        d0[0] = 1;
        rep(t, L)
        {
            vll d1(m);
            rep(i, m) rep(c, 26)
            {
                ll j = go[i][c];
                if (hit[j])
                    continue;
                d1[j] = (d1[j] + d0[i]) % P;
            }
            swap(d0, d1);
        }
        ll non = 0;
        rep(i, m) non = (non + d0[i]) % P;
        ll y = 0, z = 0, tot = 1;
        rep(i, L) tot *= 4;
        rep(b, tot)
        {
            string u;
            ll w = 1, x = b;
            rep(i, L)
            {
                ll c = x % 4;
                x /= 4;
                if (c == 3)
                    u += 'z', w = w * 23 % P;
                else
                    u += char('a' + c);
            }
            ll cnt = 0;
            for (auto &t : s) cnt += u.find(t) != string::npos;
            if (cnt == sn)
                y = (y + w) % P;
            if (cnt == 0)
                z = (z + w) % P;
        }
        if (ans != y)
            fail("contain all");
        if (non != z)
            fail("contain none");
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 12), q = rnd(0, 15);
        vll a(n);
        rep(i, n) a[i] = rnd(0, n - 1);
        vpll qs(q);
        rep(i, q)
        {
            ll x = rnd(0, n), y = rnd(0, n);
            qs[i] = {min(x, y), max(x, y)};
        }
#include "pattern/mo_0.inc"
        rep(i, q)
        {
            set<ll> st(a.begin() + qs[i].first, a.begin() + qs[i].second);
            if (ans[i] != (ll)st.size())
                fail("mo distinct");
        }
        vll g(n);
        ll pc = 0;
        vll in(n);
        rep(t, 30)
        {
            ll i = rnd(0, n - 1);
            if (!in[i])
                pc += g[a[i]]++;
            else
                pc -= --g[a[i]];
            in[i] ^= 1;
            ll y = 0;
            rep(x, n) rep(z, x + 1, n) if (in[x] && in[z] && a[x] == a[z]) y++;
            if (pc != y)
                fail("mo pairs");
        }
    }
    {
#include "pattern/frac_between_0.inc"
        rep(a, 0, 13) rep(b, 1, 13) rep(c, 1, 13) rep(d, 1, 13)
        {
            if (a * d >= c * b)
                continue;
            pll g = fb(fb, a, b, c, d);
            pll h = {-1, -1};
            for (ll q = 1; h.first == -1; q++)
                for (ll p = 1; p * d < c * q; p++)
                    if (a * q < p * b)
                    {
                        h = {p, q};
                        break;
                    }
            if (g != h)
                fail("frac between");
        }
        rep(it, 2000)
        {
            ll a = rnd(0, 400), b = rnd(1, 400), c = rnd(1, 400), d = rnd(1, 400);
            if (a * d >= c * b)
                continue;
            pll g = fb(fb, a, b, c, d);
            pll h = {-1, -1};
            for (ll q = 1; h.first == -1; q++)
            {
                ll p = a * q / b + 1;
                if (p * d < c * q)
                    h = {p, q};
            }
            if (g != h)
                fail("frac between 2");
        }
        ll big = 1000000000000000000LL;
        pll g = fb(fb, big - 1, big, big, big - 1);
        if (g != pll{1, 1})
            fail("frac big");
        g = fb(fb, big - 2, big, big - 1, big);
        if (g.first <= 0 || g.second <= 0 || (__int128)(big - 2) * g.second >= (__int128)g.first * big || (__int128)g.first * big >= (__int128)(big - 1) * g.second)
            fail("frac big 2");
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 9), q = rnd(0, 12), C = rnd(1, 12);
        vll w(n), v(n);
        rep(i, n) w[i] = rnd(1, 6), v[i] = rnd(1, 20);
        vpll qs(q);
        vll qc(q);
        rep(i, q)
        {
            ll x = rnd(0, n), y = rnd(0, n);
            qs[i] = {min(x, y), max(x, y)};
            qc[i] = rnd(0, C);
        }
#include "pattern/query_dnc_0.inc"
        rep(i, q)
        {
            auto [ql, qr] = qs[i];
            ll len = qr - ql, best = 0;
            rep(b, 1LL << len)
            {
                ll sw = 0, sv = 0;
                rep(k, len) if (b >> k & 1) sw += w[ql + k], sv += v[ql + k];
                if (sw <= qc[i])
                    best = max(best, sv);
            }
            if (ans[i] != best)
                fail("query dnc");
        }
    }
    rep(it, 2000)
    {
        ll m = rnd(1, 8);
        vll c(m);
#include "pattern/seg_monoid_3.inc"
        rep(q, 15)
        {
            ll x = rnd(0, m - 1);
            if (rnd(0, 3) == 0 && c[x])
                c[x]--;
            else
                c[x]++;
            seg.set(x, {c[x], x * ((c[x] + 1) / 2), x * (c[x] / 2)});
            vll b;
            rep(i, m) rep(k, c[i]) b.pub(i);
            ll od = 0, ev = 0;
            rep(i, b.size()) (i % 2 == 0 ? od : ev) += b[i];
            auto g = seg.all_prod();
            if (g[0] != (ll)b.size() || g[1] != od || g[2] != ev)
                fail("seg alt");
            ll l = rnd(0, m - 1), r = rnd(l + 1, m);
            b.clear();
            rep(i, l, r) rep(k, c[i]) b.pub(i);
            od = 0;
            rep(i, b.size()) if (i % 2 == 0) od += b[i];
            if (seg.prod(l, r)[1] != od)
                fail("seg alt range");
        }
    }
    cout << "ok fix query" << lf;
    return 0;
}
