#include "base.h"
mt19937_64 rng(11);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
int main()
{
    rep(it, 20000)
    {
        ll n = rnd(1, 12), k = rnd(1, n);
        vll a(n);
        rep(i, n) a[i] = rnd(0, 5);
#include "pattern/slide_min_0.inc"
        rep(i, n - k + 1)
        {
            ll b = INF;
            rep(j, i, i + k) b = min(b, a[j]);
            if (b != mn[i])
            {
                cout << "NG slide" << endl;
                return 1;
            }
        }
    }
    rep(it, 5000)
    {
        ll n = rnd(1, 12);
#include "pattern/interval_set_0.inc"
        vll c(n + 1, 0);
        c[0] = c[n] = 1;
        rep(q, 20)
        {
            if (rnd(0, 1) && n >= 2)
            {
                ll x = rnd(1, n - 1);
                cutp.insert(x);
                c[x] = 1;
            }
            ll x = rnd(0, n - 1);
            ll l = x, r = x + 1;
            while (!c[l]) l--;
            while (!c[r]) r++;
            if (piece(x) != pll{l, r})
            {
                cout << "NG piece" << endl;
                return 1;
            }
        }
    }
    rep(it, 5000)
    {
        ll n = rnd(1, 12);
        vll cnt(4, 0);
#include "pattern/interval_set_1.inc"
        vll b(n, 0);
        rep(q, 25)
        {
            ll ty = rnd(0, 2);
            if (ty <= 1)
            {
                ll l = rnd(0, n - 1), r = rnd(l + 1, n), v = rnd(0, 3);
                paint(l, r, v);
                rep(i, l, r) b[i] = v;
            }
            else
            {
                ll x = rnd(0, n - 1), v = rnd(0, 3);
                auto itx = prev(seg.upper_bound(x));
                ll l = itx->first, r = itx->second.first;
                ll bl = x, br = x + 1;
                while (bl > 0 && b[bl - 1] == b[x]) bl--;
                while (br < n && b[br] == b[x]) br++;
                if (l != bl || r != br || itx->second.second != b[x])
                {
                    cout << "NG find" << endl;
                    return 1;
                }
                paint(l, r, v);
                rep(i, l, r) b[i] = v;
            }
            vll cc(4, 0);
            rep(i, n) cc[b[i]]++;
            if (cc != cnt)
            {
                cout << "NG cnt" << endl;
                return 1;
            }
            ll p = 0, lastv = -1;
            for (auto [l, rv] : seg)
            {
                auto [r, v] = rv;
                if (l != p || r <= l || v == lastv)
                {
                    cout << "NG shape" << endl;
                    return 1;
                }
                rep(i, l, r) if (b[i] != v)
                {
                    cout << "NG val" << endl;
                    return 1;
                }
                p = r;
                lastv = v;
            }
            if (p != n)
            {
                cout << "NG cover" << endl;
                return 1;
            }
        }
    }
    cout << "ok snippets slide_min interval_set" << lf;
    return 0;
}
