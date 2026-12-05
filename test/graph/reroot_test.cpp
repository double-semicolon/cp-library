#include "graph/reroot.h"

mt19937_64 rng(17);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

struct S
{
    ll s, c;
};

int main()
{
    const ll Q = 1000000007;
    if (!reroot<ll>(vvll(), 0, [](ll a, ll b) { return a + b; }, [](ll x, ll, ll) { return x; }, [](ll x, ll) { return x; }).empty())
        fail("empty");
    rep(it, 4000)
    {
        ll n = rnd(1, 10);
        vll lab(n);
        iota(lab.begin(), lab.end(), 0);
        shuffle(lab.begin(), lab.end(), rng);
        vvpll g(n);
        vvll gu(n);
        rep(i, 1, n)
        {
            ll a = lab[i], b = lab[rnd(0, i - 1)], w = rnd(1, 9);
            g[a].push_back({b, w});
            g[b].push_back({a, w});
            gu[a].push_back(b);
            gu[b].push_back(a);
        }
        auto brute = [&](auto merge, auto lift, auto fin, auto e, ll r)
        {
            auto dfs = [&](auto &&f, ll v, ll p) -> decltype(e)
            {
                auto x = e;
                for (auto [c, w] : g[v])
                    if (c != p)
                        x = merge(x, lift(f(f, c, v), c, v, w));
                return fin(x, v);
            };
            return dfs(dfs, r, -1);
        };
        {
            auto mg = [](ll a, ll b) { return max(a, b); };
            auto lf4 = [](ll x, ll, ll, ll w) { return x + w; };
            auto lf3 = [](ll x, ll, ll) { return x + 1; };
            auto lf1 = [](ll x, ll, ll, ll) { return x + 1; };
            auto fn = [](ll x, ll) { return x; };
            vll a = reroot<ll>(g, 0, mg, lf4, fn), b = reroot<ll>(gu, 0, mg, lf3, fn);
            rep(r, n) if (a[r] != brute(mg, lf4, fn, 0LL, r) || b[r] != brute(mg, lf1, fn, 0LL, r)) fail("far");
        }
        {
            auto mg = [](S a, S b) { return S{a.s + b.s, a.c + b.c}; };
            auto lf4 = [](S x, ll, ll, ll w) { return S{x.s + x.c * w, x.c}; };
            auto fn = [](S x, ll) { return S{x.s, x.c + 1}; };
            vector<S> a = reroot<S>(g, S{0, 0}, mg, lf4, fn);
            rep(r, n)
            {
                S e = brute(mg, lf4, fn, S{0, 0}, r);
                if (a[r].s != e.s || a[r].c != e.c || e.c != n)
                    fail("sum");
            }
        }
        {
            auto mg = [&](ll a, ll b) { return a * b % Q; };
            auto lf4 = [&](ll x, ll v, ll p, ll w) { return (x * 31 + v * 7 + p * 3 + w) % Q; };
            auto fn = [&](ll x, ll v) { return (x * 17 + v + 1) % Q; };
            vll a = reroot<ll>(g, 1, mg, lf4, fn);
            rep(r, n) if (a[r] != brute(mg, lf4, fn, 1LL, r)) fail("hash");
        }
    }
    cout << "ok reroot" << lf;
    return 0;
}
