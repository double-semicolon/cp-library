#include "base.h"
mt19937_64 rng(17);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
int main()
{
    rep(it, 20000)
    {
        ll n = rnd(0, 6), q = rnd(0, 6);
        vll l(n), r(n), w(n), x(q);
        rep(i, n)
        {
            l[i] = rnd(0, 8);
            r[i] = rnd(l[i], 8);
            w[i] = rnd(0, 5);
        }
        rep(j, q) x[j] = rnd(0, 8);
#include "pattern/event_sort_0.inc"
        rep(j, q)
        {
            ll b = -1;
            rep(i, n) if (l[i] <= x[j] && x[j] <= r[i]) b = max(b, w[i]);
            if (b != ans[j])
            {
                cout << "NG event" << endl;
                return 1;
            }
        }
        vector<array<ll, 3>> e2;
        rep(i, n)
        {
            e2.pub({l[i], 0, i});
            e2.pub({r[i], 1, i});
        }
        rep(j, q) e2.pub({x[j], 2, j});
        sort(all(e2));
        multiset<ll> a2;
        for (auto [p, ty, id] : e2)
        {
            if (ty == 0)
                a2.insert(w[id]);
            else if (ty == 1)
                a2.erase(a2.find(w[id]));
            else
            {
                ll b = -1;
                rep(i, n) if (l[i] <= x[id] && x[id] < r[i]) b = max(b, w[i]);
                ll got = a2.empty() ? -1 : *a2.rbegin();
                if (b != got)
                {
                    cout << "NG halfopen" << endl;
                    return 1;
                }
            }
        }
    }
    cout << "ok snippets event_sort" << lf;
    return 0;
}
