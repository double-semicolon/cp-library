#include "ds/bit.h"
#include "math/mpow.h"
mt19937_64 rng(17);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
int main()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 9);
        vll a(n);
        rep(i, n) a[i] = rnd(0, 6);
        {
            ll k = rnd(1, 12);
            vll c(n);
            rep(i, n) c[i] = rnd(-5, 5);
#include "pattern/slide_min_1.inc"
            vll b(n);
            b[0] = c[0];
            rep(i, 1, n)
            {
                ll mn = INF;
                rep(j, max(0LL, i - k), i) mn = min(mn, b[j]);
                b[i] = mn + c[i];
            }
            if (dp != b)
                fail("slide dp");
        }
        {
            vll o = a;
            ll x = rnd(-2, 14);
            sort(a.begin(), a.end());
#include "pattern/sorted_count_2.inc"
            ll b = 0;
            rep(i, n) rep(j, i + 1, n) if (o[i] + o[j] <= x) b++;
            if (res != b)
                fail("pair count");
            ll c1 = lower_bound(a.begin(), a.end(), x) - a.begin();
            ll near = INF;
            if (c1 < n)
                near = a[c1];
            if (c1 > 0 && abs(a[c1 - 1] - x) < abs(near - x))
                near = a[c1 - 1];
            ll bn = INF;
            for (ll v : o) bn = min(bn, abs(v - x));
            if (abs(near - x) != bn)
                fail("nearest");
            a = o;
        }
        {
            ll q = rnd(1, 6);
            vll l(q), r(q), x(q);
            rep(i, q) l[i] = rnd(0, n), r[i] = rnd(l[i], n), x[i] = rnd(-1, 7);
#include "pattern/offline_query_1.inc"
            rep(i, q)
            {
                ll b = 0;
                rep(j, l[i], r[i]) if (a[j] <= x[i]) b++;
                if (ans[i] != b)
                    fail("offline threshold");
            }
        }
        {
            vll p(n);
            iota(p.begin(), p.end(), 0);
            shuffle(p.begin(), p.end(), rng);
            ll k = it % 3 == 0 ? rnd(0, 1000000000000000000LL) : rnd(0, 30);
#include "pattern/perm_cycle_0.inc"
#include "pattern/perm_cycle_2.inc"
            ll K = rnd(0, 40);
            rep(v, n)
            {
                ll u = v;
                if (k <= 30)
                {
                    rep(i, k) u = p[u];
                    if (res[v] != u)
                        fail("perm k");
                }
            }
            for (auto &c : cyc)
            {
                ll len = c.size();
                ll st = mpow(2, K, len);
                rep(j, len)
                {
                    ll u = c[j];
                    rep(i, 1LL << min(K, 20LL)) u = p[u];
                    if (K <= 20 && c[(j + st) % len] != u)
                        fail("perm 2^K");
                }
            }
            if (k > 30)
            {
                vll two(n);
                rep(v, n) two[v] = v;
                for (auto &c : cyc)
                {
                    ll len = c.size();
                    rep(j, len) two[c[j]] = c[(j + k % len) % len];
                }
                if (two != res)
                    fail("perm big");
            }
        }
        {
            ll m = 5;
            vll b(n);
            rep(i, n) a[i] = rnd(0, 4), b[i] = rnd(0, m - 1);
#include "pattern/value_index_1.inc"
            ll w = 0;
            rep(i, n) rep(j, n) if (a[i] >= a[j] && b[i] <= b[j]) w++;
            if (res != w)
                fail("two cond");
        }
        {
            ll k = rnd(1, 15);
            rep(i, n) a[i] = rnd(0, 6);
#include "pattern/two_pointers_1.inc"
            ll b = INF, cnt = 0, c2 = 0;
            rep(l, n)
            {
                ll s2 = 0;
                rep(x, l, n)
                {
                    s2 += a[x];
                    if (s2 >= k)
                        b = min(b, x - l + 1), cnt++;
                }
            }
            {
                ll r2 = 0, s2 = 0;
                rep(l, n)
                {
                    while (r2 < n && s2 < k) s2 += a[r2], r2++;
                    if (s2 >= k)
                        c2 += n - r2 + 1;
                    s2 -= a[l];
                }
            }
            if (best != b || cnt != c2)
                fail("shortest window");
        }
        {
            rep(i, n) a[i] = rnd(0, 31);
#include "pattern/xor_basis_0.inc"
            for (ll x : a) add(x);
            map<ll, ll> ways;
            rep(s, 1LL << n)
            {
                ll x = 0;
                rep(i, n) if (s >> i & 1) x ^= a[i];
                ways[x]++;
            }
            ll sz0 = bs.size();
            for (auto [v, c] : ways)
                if (c != (1LL << (n - sz0)))
                    fail("basis ways");
#include "pattern/xor_basis_1.inc"
            if ((ll)ways.size() != (1LL << sz))
                fail("basis count");
            ll k = 0;
            for (auto [v, c] : ways)
            {
                ll x = 0;
                rep(j, sz) if (k >> j & 1) x ^= bs[j];
                if (x != v)
                    fail("basis kth");
                k++;
            }
        }
        {
            set<ll> fr;
            rep(i, n) if (rnd(0, 1)) fr.insert(i);
            fr.insert(-1);
            ll x = rnd(0, n - 1);
            ll p = *prev(fr.upper_bound(x));
            ll b = -1;
            rep(i, x + 1) if (fr.count(i)) b = i;
            if (p != b)
                fail("prev free");
        }
        {
            ll m = rnd(1, 4);
            vll f(1LL << m);
            rep(s, 1LL << m) f[s] = rnd(-5, 5);
            vll o = f;
            rep(i, m) rep(s, 1LL << m) if (s >> i & 1) f[s] += f[s ^ (1LL << i)];
            rep(s, 1LL << m)
            {
                ll w = 0;
                rep(t, 1LL << m) if ((s & t) == 0) w += o[t];
                if (f[((1LL << m) - 1) ^ s] != w)
                    fail("disjoint");
            }
            vll g = o;
            rep(i, m) rep(s, 1LL << m) if (!(s >> i & 1)) g[s] += g[s | (1LL << i)];
            rep(i, m) rep(s, 1LL << m) if (!(s >> i & 1)) g[s] -= g[s | (1LL << i)];
            if (g != o)
                fail("superset back");
        }
    }
    ll x = 0;
    rep(n, 0, 2000)
    {
        x ^= n;
        ll f[4] = {n, 1, n + 1, 0};
        if (x != f[n % 4])
            fail("xor 0..n");
    }
    cout << "ok forms2" << lf;
    return 0;
}
