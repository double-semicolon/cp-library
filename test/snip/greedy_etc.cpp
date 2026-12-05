#include "ds/topk.h"
mt19937_64 rng(77);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
ll f_iv(ll n, vll l, vll r)
{
#include "pattern/interval_greedy_0.inc"
    return cnt;
}
bool f_dl(ll n, vll a, vll b)
{
#include "pattern/exchange_order_0.inc"
    return ok;
}
void f_so(vpll &v)
{
#include "pattern/exchange_order_1.inc"
}
ll f_pq(ll n, ll m, vll a, vll b)
{
#include "pattern/pq_greedy_0.inc"
    return ans;
}
pair<vll, vll> f_hm(vll a, ll M)
{
#include "pattern/harmonic_0.inc"
#include "pattern/harmonic_1.inc"
    return {mul, f};
}
vvll f_cy(ll n, vll p)
{
#include "pattern/perm_cycle_0.inc"
    return cyc;
}
vvll f_nx(string s, ll n)
{
#include "pattern/next_char_0.inc"
    return nx;
}
int main()
{
    rep(it, 3000)
    {
        ll n = rnd(0, 9);
        vll l(n), r(n);
        rep(i, n)
        {
            l[i] = rnd(0, 8);
            r[i] = rnd(l[i] + 1, 10);
        }
        ll best = 0;
        rep(m, 1LL << n)
        {
            bool ok = true;
            rep(i, n) rep(j, i + 1, n) if ((m >> i & 1) && (m >> j & 1) && max(l[i], l[j]) < min(r[i], r[j])) ok = false;
            if (ok)
                best = max(best, (ll)__builtin_popcountll(m));
        }
        if (f_iv(n, l, r) != best)
            fail("interval");
        ll pts = 0;
        {
            ll bp = n + 1;
            rep(m, 1LL << 11)
            {
                bool ok = true;
                rep(i, n)
                {
                    bool h = false;
                    rep(x, l[i], r[i]) if (m >> x & 1) h = true;
                    if (!h)
                        ok = false;
                }
                if (ok)
                    bp = min(bp, (ll)__builtin_popcountll(m));
            }
            pts = bp;
        }
        if (pts != best)
            fail("interval points");
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 7);
        vll a(n), b(n);
        rep(i, n)
        {
            a[i] = rnd(1, 5);
            b[i] = rnd(1, 20);
        }
        vll id(n);
        iota(all(id), 0);
        bool any = false;
        do
        {
            ll t = 0;
            bool ok = true;
            for (ll i : id)
            {
                t += a[i];
                if (t > b[i])
                    ok = false;
            }
            if (ok)
                any = true;
        } while (next_permutation(all(id)));
        if (f_dl(n, a, b) != any)
            fail("deadline");
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 7);
        vpll v(n);
        rep(i, n)
        {
            v[i] = {rnd(0, 5), rnd(0, 5)};
            if (v[i].first == 0 && v[i].second == 0)
                v[i].first = 1;
        }
        auto val = [&](const vpll &w)
        {
            ll x = 0, s = 0;
            for (auto [p, q] : w)
            {
                s += x * q;
                x += p;
            }
            return s;
        };
        vpll w = v;
        sort(all(w));
        ll best = 0;
        do
        {
            best = max(best, val(w));
        } while (next_permutation(all(w)));
        f_so(v);
        if (val(v) != best)
            fail("exchange sort");
    }
    rep(it, 3000)
    {
        ll n = rnd(0, 7), m = rnd(1, 6);
        vll a(n), b(n);
        rep(i, n)
        {
            a[i] = rnd(1, 8);
            b[i] = rnd(1, 9);
        }
        ll best = 0;
        auto go = [&](auto &&self, ll d, ll used, ll s) -> void
        {
            if (d > m)
            {
                best = max(best, s);
                return;
            }
            self(self, d + 1, used, s);
            rep(i, n) if (!(used >> i & 1) && a[i] <= d) self(self, d + 1, used | 1LL << i, s + b[i]);
        };
        go(go, 1, 0, 0);
        if (f_pq(n, m, a, b) != best)
            fail("pq greedy");
    }
    rep(it, 3000)
    {
        ll M = rnd(1, 30), n = rnd(0, 12);
        vll a(n);
        rep(i, n) a[i] = rnd(1, M);
        auto [mul, f] = f_hm(a, M);
        rep(d, 1, M + 1)
        {
            ll c = 0, g = 0;
            rep(i, n) if (a[i] % d == 0) c++;
            rep(i, n) rep(j, i + 1, n) if (gcd(a[i], a[j]) == d) g++;
            if (mul[d] != c || f[d] != g)
                fail("harmonic");
        }
    }
    rep(it, 2000)
    {
        ll n = rnd(1, 7);
        vll p(n);
        iota(all(p), 0);
        shuffle(all(p), rng);
        vvll cyc = f_cy(n, p);
        vll seen(n, 0);
        for (auto &c : cyc)
        {
            ll L = c.size();
            rep(i, L)
            {
                if (p[c[i]] != c[(i + 1) % L])
                    fail("cycle order");
                seen[c[i]]++;
            }
        }
        rep(i, n) if (seen[i] != 1) fail("cycle cover");
        vll q = p;
        ll ops = 0;
        for (auto &c : cyc)
            rep(i, 1, (ll)c.size())
            {
                swap(q[c[0]], q[c[i]]);
                ops++;
            }
        rep(i, n) if (q[i] != i) fail("cycle swap sort");
        if (ops != n - (ll)cyc.size())
            fail("cycle ops");
        map<vll, ll> ds;
        queue<vll> que;
        vll e(n);
        iota(all(e), 0);
        ds[e] = 0;
        que.push(e);
        while (!que.empty())
        {
            vll c = que.front();
            que.pop();
            ll dc = ds[c];
            rep(i, n) rep(j, i + 1, n)
            {
                swap(c[i], c[j]);
                if (!ds.count(c))
                {
                    ds[c] = dc + 1;
                    que.push(c);
                }
                swap(c[i], c[j]);
            }
        }
        if (ds[p] != ops)
            fail("cycle min swaps");
        ll s = rnd(0, n - 1), K = rnd(0, 50);
        ll v = s;
        rep(i, K) v = p[v];
        for (auto &c : cyc)
            rep(i, (ll)c.size()) if (c[i] == s && c[(i + K % (ll)c.size()) % (ll)c.size()] != v) fail("cycle jump");
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 10);
        string s(n, 'a');
        rep(i, n) s[i] = 'a' + rnd(0, 3);
        vvll nx = f_nx(s, n);
        rep(i, n + 1) rep(c, 26)
        {
            ll x = n;
            rep(j, i, n) if (s[j] == 'a' + c)
            {
                x = j;
                break;
            }
            if (nx[i][c] != x)
                fail("next char");
        }
        ll K = rnd(1, n);
        string best(K, 'z' + 1);
        rep(m, 1LL << n) if (__builtin_popcountll(m) == K)
        {
            string t;
            rep(i, n) if (m >> i & 1) t += s[i];
            best = min(best, t);
        }
        string got;
        ll pos = 0;
        rep(k, K)
        {
            rep(c, 26)
            {
                ll j = nx[pos][c];
                if (j < n && n - j >= K - k)
                {
                    got += 'a' + c;
                    pos = j + 1;
                    break;
                }
            }
        }
        if (got != best)
            fail("smallest subsequence");
        ll tl = rnd(1, 6);
        string t(tl, 'a');
        rep(i, tl) t[i] = 'a' + rnd(0, 3);
        ll bans = -1;
        {
            string big;
            rep(i, tl + 1) big += s;
            ll j = 0;
            rep(i, (ll)big.size())
            {
                if (j < tl && big[i] == t[j])
                    j++;
                if (j == tl)
                {
                    bans = i + 1;
                    break;
                }
            }
        }
        ll ans = 0, cur = 0, lap = 0;
        bool ok = true;
        for (char ch : t)
        {
            ll c = ch - 'a';
            if (nx[0][c] == n)
            {
                ok = false;
                break;
            }
            if (nx[cur][c] == n)
            {
                lap++;
                cur = 0;
            }
            cur = nx[cur][c] + 1;
            ans = lap * n + cur;
        }
        if (!ok)
            ans = -1;
        if (ans != bans)
            fail("impurity");
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 8), k = rnd(1, n);
        vll a(n);
        rep(i, n) a[i] = rnd(-9, 9);
#include "src/ds/topk_0.inc"
        rep(q, 10)
        {
            ll p = rnd(0, n - 1);
            ll x = a[p], y = rnd(-9, 9);
#include "src/ds/topk_1.inc"
            a[p] = y;
            vll b = a;
            sort(b.rbegin(), b.rend());
            ll es = 0;
            rep(i, k) es += b[i];
            if (s != es || v != b[k - 1])
                fail("topk card");
        }
    }
    cout << "ok snippets f" << lf;
    return 0;
}
