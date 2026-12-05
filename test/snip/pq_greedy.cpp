#include "base.h"
mt19937_64 rng(47);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
int main()
{
    rep(it, 30000)
    {
        ll n = rnd(0, 8);
        vll t(n), d(n);
        rep(i, n) t[i] = rnd(1, 6), d[i] = rnd(1, 15);
#include "pattern/pq_greedy_1.inc"
        ll br = 0;
        rep(m, 1LL << n)
        {
            vpll js;
            rep(i, n) if (m >> i & 1) js.pub({d[i], t[i]});
            sort(all(js));
            ll cur = 0;
            bool ok = true;
            for (auto [dd, tt] : js)
            {
                cur += tt;
                if (cur > dd) ok = false;
            }
            if (ok) br = max(br, (ll)js.size());
        }
        if (br != ans)
        {
            cout << "NG regret " << br << " " << ans << endl;
            return 1;
        }
    }
    cout << "ok snippets regret greedy" << lf;
    return 0;
}
