#include "base.h"
mt19937_64 rng(13);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
const ll P = 998244353;
int main()
{
    rep(it, 5000)
    {
        ll n = rnd(1, 8);
        vll a(n);
        rep(i, n) a[i] = rnd(-5, 5);
#include "pattern/circular_0.inc"
        rep(i, n) rep(len, n + 1)
        {
            ll b = 0;
            rep(j, len) b += a[(i + j) % n];
            if (b != arc(i, len))
            {
                cout << "NG arc" << endl;
                return 1;
            }
        }
    }
    rep(n, 2, 8) rep(m, 1, 5)
    {
#include "pattern/circular_1.inc"
        ll tot = 1, br = 0;
        rep(i, n) tot *= m;
        rep(x, tot)
        {
            vll c(n);
            ll y = x;
            rep(i, n) c[i] = y % m, y /= m;
            bool ok = true;
            rep(i, n) if (c[i] == c[(i + 1) % n]) ok = false;
            br += ok;
        }
        if (br != ans)
        {
            cout << "NG ring " << n << " " << m << " " << br << " " << ans << endl;
            return 1;
        }
    }
    rep(it, 3000)
    {
        ll n = rnd(0, 8);
        vll a(n);
        rep(i, n) a[i] = rnd(0, 30);
        {
#include "pattern/bitset_0.inc"
            vector<char> can(400, 0);
            can[0] = 1;
            for (ll x : a)
                for (ll v = 399 - x; v >= 0; v--)
                    if (can[v])
                        can[v + x] = 1;
            rep(v, 400) if ((bool)dp[v] != (bool)can[v])
            {
                cout << "NG subset" << endl;
                return 1;
            }
        }
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 9);
        vs s(n, string(n, '0'));
        rep(i, n) rep(j, i + 1, n) if (rnd(0, 1)) s[i][j] = s[j][i] = '1';
        {
#include "pattern/bitset_1.inc"
            ll br = 0;
            rep(i, n) rep(j, i + 1, n) rep(k, j + 1, n) if (s[i][j] == '1' && s[j][k] == '1' && s[i][k] == '1') br++;
            if (br != ans)
            {
                cout << "NG tri" << endl;
                return 1;
            }
        }
    }
    cout << "ok snippets circular bitset" << lf;
    return 0;
}
