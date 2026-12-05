#include "base.h"
mt19937_64 rg(4);
ll rnd(ll l, ll r) { return l + (ll)(rg() % (ull)(r - l + 1)); }
int main()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 9);
        vll a(n), b(n);
        rep(i, n) a[i] = rnd(0, 3), b[i] = rnd(0, 3);
#include "pattern/set_hash_0.inc"
        vector<ull> pb(n + 1, 0), sa(n + 1, 0), sb(n + 1, 0);
        rep(i, n) pb[i + 1] = pb[i] + h(b[i]);
        set<ll> seen, seen2;
        rep(i, n) sa[i + 1] = sa[i] + (seen.insert(a[i]).second ? h(a[i]) : 0);
        rep(i, n) sb[i + 1] = sb[i] + (seen2.insert(b[i]).second ? h(b[i]) : 0);
        rep(l, n) rep(r, l + 1, n + 1) rep(L, n) rep(R, L + 1, n + 1)
        {
            vll x(a.begin() + l, a.begin() + r), y(b.begin() + L, b.begin() + R);
            sort(all(x)), sort(all(y));
            if ((x == y) != (pa[r] - pa[l] == pb[R] - pb[L]))
            {
                cout << "NG multiset" << endl;
                return 1;
            }
        }
        rep(x, n + 1) rep(y, n + 1)
        {
            set<ll> p(a.begin(), a.begin() + x), q(b.begin(), b.begin() + y);
            if ((p == q) != (sa[x] == sb[y]))
            {
                cout << "NG set" << endl;
                return 1;
            }
        }
    }
    cout << "ok snippets p" << lf;
    return 0;
}
