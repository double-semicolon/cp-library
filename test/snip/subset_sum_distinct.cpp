#include "base.h"
mt19937_64 rng(23);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
const ll P = 998244353;
int main()
{
    rep(it, 2000)
    {
        ll n = rnd(0, 6);
        vll a(1LL << n);
        for (ll &x : a) x = rnd(-9, 9);
        {
#include "pattern/subset_sum_0.inc"
            rep(s, 1LL << n)
            {
                ll b = 0;
                rep(t, 1LL << n) if ((t & s) == t) b += a[t];
                if (b != f[s])
                {
                    cout << "NG sub" << endl;
                    return 1;
                }
            }
            rep(i, n) rep(s, 1LL << n) if (s >> i & 1) f[s] -= f[s ^ (1LL << i)];
            if (f != a)
            {
                cout << "NG inv" << endl;
                return 1;
            }
        }
        {
            vll f = a;
            rep(i, n) rep(s, 1LL << n) if (!(s >> i & 1)) f[s] += f[s | (1LL << i)];
            rep(s, 1LL << n)
            {
                ll b = 0;
                rep(t, 1LL << n) if ((t & s) == s) b += a[t];
                if (b != f[s])
                {
                    cout << "NG sup" << endl;
                    return 1;
                }
            }
        }
    }
    rep(it, 5000)
    {
        ll len = rnd(0, 11);
        string s;
        rep(i, len) s += (char)('a' + rnd(0, 2));
#include "pattern/distinct_subseq_0.inc"
        set<string> st;
        rep(m, 1, 1LL << len)
        {
            string t;
            rep(i, len) if (m >> i & 1) t += s[i];
            st.insert(t);
        }
        if ((ll)st.size() != ans)
        {
            cout << "NG distinct" << endl;
            return 1;
        }
    }
    cout << "ok snippets subset_sum distinct_subseq" << lf;
    return 0;
}
