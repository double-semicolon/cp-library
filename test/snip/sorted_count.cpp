#include "base.h"
int main()
{
    mt19937_64 rng(9);
    auto rnd = [&](ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); };
    rep(it, 20000)
    {
        ll n = rnd(0, 10), x = rnd(-6, 6), l = rnd(-6, 6), r = rnd(l, 6), k = rnd(-5, 10);
        vll a(n);
        rep(i, n) a[i] = rnd(-5, 5);
        vll b = a;
#include "pattern/sorted_count_0.inc"
#include "pattern/sorted_count_1.inc"
        ll e1 = 0, e2 = 0, e3 = 0, e4 = 0, e5 = 0;
        for (ll v : b) e1 += v < x, e2 += v <= x, e3 += v >= x, e4 += v > x, e5 += l <= v && v <= r;
        if (c1 != e1 || c2 != e2 || c3 != e3 || c4 != e4 || c5 != e5)
            return cout << "NG sorted" << endl, 1;
        if (c1 < n && a[c1] != *min_element(a.begin() + c1, a.end()))
            return cout << "NG ge" << endl, 1;
        if (c1 < n && a[c1] < x)
            return cout << "NG ge2" << endl, 1;
        if (c2 > 0 && a[c2 - 1] > x)
            return cout << "NG le" << endl, 1;
        {
            a = b;
#include "pattern/bit_search_0.inc"
            ll e = 0;
            auto dfs = [&](auto &&f, ll i, ll s) -> void
            {
                if (i == n)
                {
                    e += s == k;
                    return;
                }
                f(f, i + 1, s);
                f(f, i + 1, s + a[i]);
            };
            dfs(dfs, 0, 0);
            if (cnt != e)
                return cout << "NG bit" << endl, 1;
        }
    }
    cout << "ok sorted_count bit_search" << lf;
}
