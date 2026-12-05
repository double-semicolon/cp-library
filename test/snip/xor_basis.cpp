#include "base.h"
mt19937_64 rng(37);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
#define CHK(c) if (!(c)) { cout << "NG " << #c << endl; return 1; }
int main()
{
    rep(it, 20000)
    {
        ll B = rnd(1, 6), n = rnd(0, 8);
#include "pattern/xor_basis_0.inc"
        vector<char> sp(1LL << B, 0);
        sp[0] = 1;
        rep(i, n)
        {
            ll x = rnd(0, (1LL << B) - 1);
            bool was = sp[x];
            bool got = add(x);
            CHK(got == !was);
            vector<char> ns = sp;
            rep(v, 1LL << B) if (sp[v]) ns[v ^ x] = 1;
            sp = ns;
            ll cnt = 0, mx = 0;
            rep(v, 1LL << B) if (sp[v]) cnt++, mx = v;
            CHK(cnt == (1LL << bs.size()));
            ll r = 0; for (ll b : bs) r = max(r, r ^ b);
            CHK(r == mx);
            rep(v, 1LL << B)
            {
                ll y = v;
                for (ll b : bs) y = min(y, y ^ b);
                CHK((y == 0) == (bool)sp[v]);
            }
        }
    }
    {
        vll bs;
        auto add = [&](ll x)
        {
            for (ll b : bs) x = min(x, x ^ b);
            if (x == 0)
                return false;
            bs.pub(x);
            sort(rall(bs));
            return true;
        };
        rep(i, 2000) add(rnd(0, (1LL << 60) - 1));
        CHK(bs.size() == 60);
    }
    cout << "ok snippets xor_basis" << lf;
    return 0;
}
