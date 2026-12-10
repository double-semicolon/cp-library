#include "ds/segtree.h"
mt19937_64 rng(5151);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
const ll P = 998244353;
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
struct M_AltT
{
    using S = array<ll, 3>;
    static S op(S a, S b)
    {
        if (a[0] % 2)
            swap(b[1], b[2]);
        return {a[0] + b[0], a[1] + b[1], a[2] + b[2]};
    }
    static S e() { return {0, 0, 0}; }
};
int main()
{
    rep(it, 300)
    {
        ll m = rnd(1, 2000);
        vll b(m);
#include "pattern/mo_1.inc"
        rep(t, 60)
        {
            ll v = rnd(0, m - 1), x = rnd(-5, 5);
            upd(v, x);
            b[v] += x;
            ll l = rnd(0, m), r = rnd(0, m);
            if (l > r)
                swap(l, r);
            ll y = 0;
            rep(i, l, r) y += b[i];
            if (qry(l, r) != y)
                fail("sqrt range");
            if (qry(l, l) != 0)
                fail("sqrt empty");
        }
        ll y = 0;
        rep(i, m) y += b[i];
        if (qry(0, m) != y)
            fail("sqrt whole");
    }
    rep(it, 2000)
    {
        ll n = rnd(1, 12), q = rnd(0, 15);
        vll a(n);
        rep(i, n) a[i] = rnd(0, n - 1);
        vpll qs(q);
        vll qx(q);
        rep(i, q)
        {
            ll x = rnd(0, n), y = rnd(0, n);
            qs[i] = {min(x, y), max(x, y)};
            qx[i] = rnd(0, n);
        }
        ll m = n;
#include "pattern/mo_1.inc"
        ll B = max(1LL, (ll)(n / sqrt((ld)max(q, 1LL))));
        vll od(q);
        iota(all(od), 0);
        sort(all(od), [&](ll i, ll j)
        {
            ll bi = qs[i].fi / B, bj = qs[j].fi / B;
            if (bi != bj)
                return bi < bj;
            return bi % 2 ? qs[i].se > qs[j].se : qs[i].se < qs[j].se;
        });
        vll ans(q);
        auto add = [&](ll i)
        {
            upd(a[i], 1);
        };
        auto del = [&](ll i)
        {
            upd(a[i], -1);
        };
        ll l = 0, r = 0;
        for (ll i : od)
        {
            auto [ql, qr] = qs[i];
            while (l > ql) add(--l);
            while (r < qr) add(r++);
            while (l < ql) del(l++);
            while (r > qr) del(--r);
            ans[i] = qry(0, qx[i]);
        }
        rep(i, q)
        {
            ll y = 0;
            rep(j, qs[i].first, qs[i].second) y += a[j] < qx[i];
            if (ans[i] != y)
                fail("mo sqrt");
        }
    }
    rep(it, 400)
    {
        map<ll, ll> b;
#include "pattern/dyn_segtree_0.inc"
        vll ps;
        rep(t, 60)
        {
            ll p;
            ll k = rnd(0, 5);
            if (k == 0 && ps.size())
                p = ps[rnd(0, (ll)ps.size() - 1)];
            else if (k == 1)
                p = rnd(0, 20);
            else if (k == 2)
                p = LIM - 1 - rnd(0, 20);
            else if (k == 3 && ps.size())
                p = min(LIM - 1, max(0LL, ps[rnd(0, (ll)ps.size() - 1)] + rnd(-3, 3)));
            else
                p = rnd(0, LIM - 1);
            ps.pub(p);
            ll x = rnd(-9, 9);
            upd(upd, 1, 0, LIM, p, x);
            b[p] = x;
            ll ql = ps[rnd(0, (ll)ps.size() - 1)] + rnd(-2, 2), qr = rnd(0, 3) ? ps[rnd(0, (ll)ps.size() - 1)] + rnd(-2, 2) : rnd(0, LIM);
            ql = min(LIM, max(0LL, ql));
            qr = min(LIM, max(0LL, qr));
            if (ql > qr)
                swap(ql, qr);
            ll y = 0, z = 0;
            for (auto [i, v] : b)
            {
                z += v;
                if (ql <= i && i < qr)
                    y += v;
            }
            if (qry(qry, 1, 0, LIM, ql, qr) != y)
                fail("dyn range");
            if (d[1] != z)
                fail("dyn whole");
            ll g = ps[rnd(0, (ll)ps.size() - 1)];
            if (qry(qry, 1, 0, LIM, g, g + 1) != b[g])
                fail("dyn point");
            ll h = rnd(0, LIM - 1);
            if (qry(qry, 1, 0, LIM, h, h + 1) != (b.count(h) ? b[h] : 0))
                fail("dyn untouched");
        }
        if (d[0] != 0 || lc[0] || rc[0])
            fail("dyn null");
    }
    rep(it, 400)
    {
        map<ll, ll> b;
#include "pattern/dyn_segtree_0.inc"
        vll ps;
        rep(t, 40)
        {
            ll k = rnd(0, 3);
            ll p = k == 0 ? rnd(-6, 6) : k == 1 ? rnd(-LIM, -LIM + 5) : k == 2 ? rnd(LIM - 5, LIM - 1) : rnd(-LIM, LIM - 1);
            ps.pub(p);
            ll x = rnd(-9, 9);
            upd(upd, 1, -LIM, LIM, p, x);
            b[p] = x;
            ll ql = rnd(0, 2) ? ps[rnd(0, (ll)ps.size() - 1)] + rnd(-2, 2) : rnd(-LIM, LIM), qr = rnd(0, 2) ? ps[rnd(0, (ll)ps.size() - 1)] + rnd(-2, 2) : rnd(-LIM, LIM);
            ql = min(LIM, max(-LIM, ql));
            qr = min(LIM, max(-LIM, qr));
            if (ql > qr)
                swap(ql, qr);
            ll y = 0, z = 0;
            for (auto [i, v] : b)
            {
                z += v;
                if (ql <= i && i < qr)
                    y += v;
            }
            if (qry(qry, 1, -LIM, LIM, ql, qr) != y)
                fail("dyn neg range");
            if (d[1] != z)
                fail("dyn neg whole");
        }
    }
    rep(it, 400)
    {
        map<ll, ll> b;
#define M_Sum M_AltT
#include "pattern/dyn_segtree_0.inc"
#undef M_Sum
        vll ps;
        rep(t, 40)
        {
            ll x;
            ll k = rnd(0, 3);
            if (k == 0 && ps.size())
                x = ps[rnd(0, (ll)ps.size() - 1)];
            else if (k == 1)
                x = rnd(1, 8);
            else
                x = rnd(1, 1000000000);
            ps.pub(x);
            ll c = qry(qry, 1, 0, LIM, x, x + 1)[0] + 1;
            upd(upd, 1, 0, LIM, x, {c, x * ((c + 1) / 2), x * (c / 2)});
            b[x]++;
            if (c != b[x])
                fail("dyn alt cnt");
            vll u;
            for (auto [i, v] : b) rep(j, v) u.pub(i);
            ll o = 0, e = 0;
            rep(i, u.size()) (i % 2 == 0 ? o : e) += u[i];
            if (d[1][0] != (ll)u.size() || d[1][1] != o || d[1][2] != e)
                fail("dyn alt");
            ll ql = rnd(0, 3) ? ps[rnd(0, (ll)ps.size() - 1)] : rnd(0, LIM), qr = rnd(0, 3) ? ps[rnd(0, (ll)ps.size() - 1)] + 1 : rnd(0, LIM);
            if (ql > qr)
                swap(ql, qr);
            o = 0;
            ll j = 0;
            for (ll i : u)
                if (ql <= i && i < qr)
                {
                    if (j % 2 == 0)
                        o += i;
                    j++;
                }
            if (qry(qry, 1, 0, LIM, ql, qr)[1] != o)
                fail("dyn alt range");
        }
    }
    rep(it, 1500)
    {
        ll n = rnd(1, 9);
        vll a(n + 1, -1);
        a[0] = 0;
        vll gg(n + 3, 1);
        gg[1] = 2;
        rep(i, 2, n + 3) gg[i] = gg[i - 1] + gg[i - 2];
        auto C = [&](ll x, ll y) -> ll
        {
            if (y < 0 || x < y)
                return 0;
            ll r = 1;
            rep(i, y) r = r * (x - i) / (i + 1);
            return r;
        };
        auto sel = [&](ll len, ll k)
        {
            len = max(len, 0LL);
            return C(len - k + 1, k);
        };
        vector<array<array<ll, 2>, 2>> v(n + 1);
        rep(i, n + 1) v[i] = {{{1, 0}, {0, 1}}};
#include "pattern/seg_monoid_1.inc"
        auto mk = [&](ll l, ll r)
        {
            M_Mat::S m{};
            ll c = a[r] - a[l], len = r - l;
            rep(x, 2) rep(y, 2)
            {
                if (y == 1 && x == 1 && len == 1)
                    continue;
                m[x][y] = y ? sel(len - 2 - x, c - 1) : sel(len - 1 - x, c);
            }
            return m;
        };
#include "pattern/seg_monoid_4.inc"
        rep(t, 12)
        {
            ll x = rnd(1, n), y = rnd(0, 2) ? rnd(0, (x + 2) / 2) : -1;
            a[x] = y;
            chg(x, y != -1);
            auto g = seg.all_prod();
            ll last = *ks.rbegin(), ans = 0;
            rep(b, 2) ans = (ans + g[0][b] * gg[max(n - last - b, 0LL)]) % P;
            ll z = 0;
            rep(b, 1LL << n)
            {
                bool f = !(b & (b >> 1));
                rep(i, 1, n + 1) if (a[i] != -1 && __builtin_popcountll(b & ((1LL << i) - 1)) != a[i]) f = false;
                z += f;
            }
            if (ans != z)
                fail("seg cut");
            set<ll> ex = {0};
            rep(i, 1, n + 1) if (a[i] != -1) ex.insert(i);
            if (ks != ex)
                fail("seg cut set");
        }
    }
    cout << "ok fill query" << lf;
    return 0;
}
