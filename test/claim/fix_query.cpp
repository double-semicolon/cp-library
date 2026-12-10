#include "ds/lazy_segtree.h"
mt19937_64 rng(99);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
int main()
{
    rep(it, 2000)
    {
        ll n = rnd(1, 9), X = 3;
        vector<map<ll, pll>> seg(X);
        rep(x, X) seg[x][0] = {n, 0};
        LazySegTree<L_AddMinCnt> lz(vpll(n, {0, 1}));
        auto cut = [&](ll c, ll x)
        {
            if (x <= 0 || x >= n)
                return;
            auto it = prev(seg[c].upper_bound(x));
            if (it->first == x)
                return;
            auto [r, v] = it->second;
            it->second = {x, v};
            seg[c][x] = {r, v};
        };
        auto join = [&](ll c, ll x)
        {
            auto it = seg[c].find(x);
            if (it == seg[c].end() || it == seg[c].begin())
                return;
            auto pv = prev(it);
            if (pv->second.second != it->second.second)
                return;
            pv->second.first = it->second.first;
            seg[c].erase(it);
        };
        auto paint = [&](ll c, ll l, ll r, ll v)
        {
            cut(c, l);
            cut(c, r);
            auto it = seg[c].find(l);
            while (it != seg[c].end() && it->first < r)
            {
                if (it->second.second != v)
                    lz.apply(it->first, it->second.first, v ? -1 : 1);
                it = seg[c].erase(it);
            }
            seg[c][l] = {r, v};
            join(c, l);
            join(c, r);
        };
        vector<set<ll>> b(n);
        rep(q, 15)
        {
            ll l = rnd(0, n - 1), r = rnd(l + 1, n), c = rnd(0, X - 1), v = rnd(0, 1);
            paint(c, l, r, v);
            rep(i, l, r)
            {
                if (v)
                    b[i].insert(c);
                else
                    b[i].erase(c);
            }
            ll ql = rnd(0, n - 1), qr = rnd(ql + 1, n);
            ll mx = -1, cn = 0;
            rep(i, ql, qr)
            {
                ll z = b[i].size();
                if (z > mx)
                    mx = z, cn = 0;
                if (z == mx)
                    cn++;
            }
            pll g = lz.prod(ql, qr);
            if (-g.first != mx || g.second != cn)
                fail("range set");
        }
    }
    cout << "ok fix query claim" << lf;
    return 0;
}
