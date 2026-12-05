#include "graph/uf.h"
mt19937_64 rng(23);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
ll C(ll n, ll k)
{
    if (k < 0 || k > n)
        return 0;
    ll r = 1;
    rep(i, k) r = r * (n - i) / (i + 1);
    return r;
}
template <class F>
void mono(const vll &a, F pop, vll &L, vll &R)
{
    ll n = a.size();
    L.assign(n, -1), R.assign(n, n);
    vll st;
    rep(i, n)
    {
        while (!st.empty() && pop(a[st.back()], a[i]))
        {
            R[st.back()] = i;
            st.pob();
        }
        if (!st.empty())
            L[i] = st.back();
        st.pub(i);
    }
}
int main()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 9);
        vll a(n);
        rep(i, n) a[i] = rnd(1, 5);
        {
            vll s = a;
            sort(s.begin(), s.end());
            ll k = rnd(1, n), w1 = 0, w2 = 0, b1 = 0, b2 = 0;
            rep(i, n) w1 += s[i] << i, w2 += s[i] * C(i, k - 1);
            rep(m, 1, 1LL << n)
            {
                ll mx = 0;
                rep(i, n) if (m >> i & 1) mx = max(mx, a[i]);
                b1 += mx;
                if (__builtin_popcountll(m) == k)
                    b2 += mx;
            }
            if (w1 != b1 || w2 != b2)
                fail("subset max");
        }
        {
            ll w1 = 0, w2 = 0, b1 = 0, b2 = 0;
            map<ll, ll> last;
            rep(i, n)
            {
                w1 += a[i] * (i + 1) * (n - i);
                ll p = last.count(a[i]) ? last[a[i]] : -1;
                w2 += (i - p) * (n - i);
                last[a[i]] = i;
            }
            rep(l, n) rep(r, l, n)
            {
                set<ll> st;
                rep(i, l, r + 1) b1 += a[i], st.insert(a[i]);
                b2 += st.size();
            }
            if (w1 != b1 || w2 != b2)
                fail("interval sums");
        }
        {
            vll L, R;
            rep(ty, 4)
            {
                if (ty == 0)
                    mono(a, [](ll x, ll y) { return x >= y; }, L, R);
                if (ty == 1)
                    mono(a, [](ll x, ll y) { return x > y; }, L, R);
                if (ty == 2)
                    mono(a, [](ll x, ll y) { return x <= y; }, L, R);
                if (ty == 3)
                    mono(a, [](ll x, ll y) { return x < y; }, L, R);
                rep(i, n)
                {
                    ll bl = -1, br = n;
                    for (ll j = i - 1; j >= 0; j--)
                    {
                        bool ok = ty == 0 ? a[j] < a[i] : ty == 1 ? a[j] <= a[i] : ty == 2 ? a[j] > a[i] : a[j] >= a[i];
                        if (ok)
                        {
                            bl = j;
                            break;
                        }
                    }
                    rep(j, i + 1, n)
                    {
                        bool ok = ty == 0 ? a[j] <= a[i] : ty == 1 ? a[j] < a[i] : ty == 2 ? a[j] >= a[i] : a[j] > a[i];
                        if (ok)
                        {
                            br = j;
                            break;
                        }
                    }
                    if (L[i] != bl || R[i] != br)
                        fail("mono table");
                }
            }
        }
        {
            ll H = rnd(1, 20);
            vll b(n);
            rep(i, n) b[i] = rnd(1, 9);
            vll dp(H + 1, INF);
            dp[0] = 0;
            rep(i, n) rep(j, 1, H + 1) chmin(dp[j], dp[max(j - a[i], 0LL)] + b[i]);
            vll d(H + 1, INF);
            d[H] = 0;
            for (ll h = H; h >= 1; h--)
                rep(i, n) chmin(d[max(h - a[i], 0LL)], d[h] + b[i]);
            if (dp[H] != d[0])
                fail("knapsack over");
        }
        {
            ll t = rnd(-10, 10);
            rep(i, n) a[i] = rnd(-5, 5);
            auto gen = [&](ll l, ll r)
            {
                vll res = {0};
                rep(i, l, r)
                {
                    ll m = res.size();
                    rep(j, m) res.pub(res[j] + a[i]);
                }
                return res;
            };
            vll x = gen(0, n / 2), y = gen(n / 2, n);
            sort(y.begin(), y.end());
            ll ans = -INF, cnt = 0, X = t;
            for (ll v : x)
            {
                ll c = upper_bound(y.begin(), y.end(), t - v) - y.begin();
                if (c > 0)
                    chmax(ans, v + y[c - 1]);
                cnt += upper_bound(y.begin(), y.end(), X - v) - lower_bound(y.begin(), y.end(), X - v);
            }
            ll b = -INF, bc = 0;
            rep(m, 1LL << n)
            {
                ll s = 0;
                rep(i, n) if (m >> i & 1) s += a[i];
                if (s <= t)
                    b = max(b, s);
                if (s == X)
                    bc++;
            }
            if (ans != b || cnt != bc)
                fail("half enum neg");
        }
        {
            vector<array<ll, 3>> es;
            vvll mx(n, vll(n, 0));
            rep(i, 1, n)
            {
                ll p = rnd(0, i - 1), w = rnd(1, 9);
                es.push_back({w, i, p});
            }
            vvpll g(n);
            for (auto [w, u, v] : es) g[u].pub({v, w}), g[v].pub({u, w});
            ll b = 0;
            rep(s, n)
            {
                vll best(n, -1);
                best[s] = 0;
                vll st = {s};
                while (!st.empty())
                {
                    ll u = st.back();
                    st.pob();
                    for (auto [v, w] : g[u])
                        if (best[v] == -1)
                            best[v] = max(best[u], w), st.pub(v);
                }
                rep(v, s + 1, n) b += best[v];
            }
            sort(es.begin(), es.end());
            UF uf(n);
            ll w2 = 0;
            for (auto [w, u, v] : es)
            {
                w2 += w * uf.size(u) * uf.size(v);
                uf.unite(u, v);
            }
            if (w2 != b)
                fail("tree max edge");
        }
    }
    cout << "ok review claims" << lf;
    return 0;
}
