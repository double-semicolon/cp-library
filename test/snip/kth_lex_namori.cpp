#include "base.h"
mt19937_64 rng(19);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
string kth(ll a, ll b, ll k)
{
#include "pattern/kth_lex_0.inc"
    return s;
}
int main()
{
    rep(a0, 0, 6) rep(b0, 0, 6)
    {
        string t = string(a0, 'a') + string(b0, 'b');
        ll k = 1;
        do
        {
            if (kth(a0, b0, k) != t)
            {
                cout << "NG kth " << a0 << " " << b0 << " " << k << endl;
                return 1;
            }
            k++;
        } while (next_permutation(t.begin(), t.end()));
    }
    if (kth(30, 30, 118264581564861424LL) != string(30, 'b') + string(30, 'a'))
    {
        cout << "NG kth big" << endl;
        return 1;
    }
    kth(200, 200, 1);
    rep(it, 5000)
    {
        ll n = rnd(3, 10);
        vvll g(n);
        set<pll> es;
        rep(v, 1, n)
        {
            ll p = rnd(0, v - 1);
            g[p].pub(v);
            g[v].pub(p);
            es.insert({p, v});
        }
        while (true)
        {
            ll x = rnd(0, n - 1), y = rnd(0, n - 1);
            if (x > y) swap(x, y);
            if (x == y || es.count({x, y})) continue;
            g[x].pub(y);
            g[y].pub(x);
            es.insert({x, y});
            break;
        }
#include "pattern/namori_0.inc"
        vpll el(es.begin(), es.end());
        auto comp = [&](ll skip, bool only_noncyc, const vll &cyc_e)
        {
            vll c(n, -1);
            rep(s0, n) if (c[s0] == -1)
            {
                c[s0] = s0;
                vll stk = {s0};
                while (!stk.empty())
                {
                    ll u = stk.back();
                    stk.pop_back();
                    rep(e, el.size())
                    {
                        if ((ll)e == skip) continue;
                        if (only_noncyc && cyc_e[e]) continue;
                        auto [x, y] = el[e];
                        ll v = x == u ? y : y == u ? x : -1;
                        if (v != -1 && c[v] == -1)
                        {
                            c[v] = s0;
                            stk.pub(v);
                        }
                    }
                }
            }
            return c;
        };
        vll cyc_e(el.size(), 0), bon(n, 0);
        rep(e, el.size())
        {
            vll c = comp(e, false, cyc_e);
            bool conn = true;
            rep(v, n) if (c[v] != c[0]) conn = false;
            if (conn)
            {
                cyc_e[e] = 1;
                bon[el[e].first] = bon[el[e].second] = 1;
            }
        }
        vll c = comp(-1, true, cyc_e);
        rep(v, n)
        {
            if (bon[v] != on[v])
            {
                cout << "NG on" << endl;
                return 1;
            }
            if (root[v] == -1 || !on[root[v]] || c[root[v]] != c[v])
            {
                cout << "NG root" << endl;
                return 1;
            }
        }
    }
    cout << "ok snippets kth_lex namori" << lf;
    return 0;
}
