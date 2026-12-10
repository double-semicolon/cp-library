#include "base.h"
#include <atcoder/convolution>
#include "math/comb.h"
#include "ds/bit.h"
const ll P = 998244353;
mt19937_64 rng(77);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
int main()
{
    rep(it, 500)
    {
        ll n = rnd(1, 9), M = rnd(1, 6), lo = rnd(0, 1);
        vll a(n);
        rep(i, n) a[i] = rnd(lo, M);
#include "pattern/contribution_3.inc"
#include "pattern/contribution_4.inc"
        vll wn(M + 1);
        ll w = 0;
        rep(l, n) rep(r, l + 1, n + 1)
        {
            vll has(M + 2);
            rep(i, l, r) has[a[i]] = 1;
            rep(c, M + 1) if (!has[c]) wn[c]++;
            rep(c, 1, M + 1) if (has[c] && !has[c - 1]) w++;
        }
        if (no != wn)
            fail("no[c]");
        if (ans != w)
            fail("blocks");
    }
    rep(it, 400)
    {
        ll n = rnd(1, 7), D = rnd(0, 4);
        vll a(n);
        rep(i, n) a[i] = rnd(1, 6);
        vll b = a;
        sort(all(b));
        ll w = 0, w2 = 0;
        do
        {
            bool ok = true;
            rep(i, n - 1) if (b[i] - D > b[i + 1]) ok = false;
            w += ok;
        } while (next_permutation(all(b)));
        vll id(n);
        rep(i, n) id[i] = i;
        do
        {
            bool ok = true;
            rep(i, n - 1) if (a[id[i]] - D > a[id[i + 1]]) ok = false;
            w2 += ok;
        } while (next_permutation(all(id)));
        Comb cb(n);
#include "guide/counting_0.inc"
        if (ans != w)
            fail("insert");
        ll x = 1;
        for (ll i = 0, j = 0; i < n; i = j)
        {
            while (j < n && a[j] == a[i]) j++;
            x = x * cb.fact[j - i] % P;
        }
        if (ans * x % P != w2)
            fail("insert distinct");
        ll w3 = 0;
        sort(all(b));
        do
        {
            bool ok = true;
            rep(i, n - 1) if (b[i] + D < b[i + 1]) ok = false;
            w3 += ok;
        } while (next_permutation(all(b)));
        if (ans != w3)
            fail("insert reverse");
    }
    rep(it, 300)
    {
        ll N = rnd(0, 7), B = rnd(1, 3);
        vll md(B);
        rep(t, B) md[t] = rnd(1, 4);
        Comb cb(N + 1);
#include "pattern/convolution_2.inc"
        ll pw = 1, w2 = 0;
        rep(i, N) pw *= B;
        set<vll> st;
        rep(c, pw)
        {
            vll k(B);
            ll t = c;
            rep(i, N) k[t % B]++, t /= B;
            bool ok = true;
            rep(t2, B) if (k[t2] % md[t2] != 0) ok = false;
            if (ok)
                w2++, st.insert(k);
        }
        if (x != (ll)st.size() || y != w2 % P)
            fail("boxes");
    }
    rep(it, 300)
    {
        ll G = rnd(1, 3);
        vll wt(G), ct(G), el;
        rep(t, G)
        {
            wt[t] = rnd(0, 1) ? rnd(0, 5) : rnd(0, P - 1), ct[t] = rnd(1, 3);
            rep(i, ct[t]) el.pub(wt[t]);
        }
        Comb cb(3);
        auto br = [&](const vll &z) {
            ll m = z.size();
            vll r(m + 1);
            rep(s, 1LL << m)
            {
                ll p = 1;
                rep(i, m) if (s >> i & 1) p = p * z[i] % P;
                r[popcnt(s)] = (r[popcnt(s)] + p) % P;
            }
            return r;
        };
#include "pattern/convolution_3.inc"
        if (h != br(el))
            fail("poly");
        ll d = rnd(0, G - 1), w = wt[d];
        vll z = el;
        z.erase(find(all(z), w));
#include "pattern/convolution_4.inc"
        if (g != br(z))
            fail("poly div");
    }
    rep(it, 200)
    {
        ll U = rnd(1, 30), K = rnd(0, 4), lo = rnd(1, 2);
        vll c(U + 1);
        rep(v, lo, U + 1) c[v] = rnd(0, 2);
#include "pattern/harmonic_2.inc"
        vvll wg(K + 1, vll(U + 1));
        auto dfs = [&](auto &&self, ll len, ll pd, ll wgt) -> void {
            wg[len][pd] = (wg[len][pd] + wgt) % P;
            if (len == K)
                return;
            rep(v, 1, U + 1) if (pd * v <= U && c[v]) self(self, len + 1, pd * v, wgt * c[v] % P);
        };
        dfs(dfs, 0, 1, 1);
        if (g != wg)
            fail("product dp");
    }
    rep(it, 400)
    {
        ll n = rnd(1, 8), Q = rnd(1, 6);
        vll a(n);
        rep(i, n) a[i] = i;
        shuffle(all(a), rng);
        if (it % 2)
            rep(i, n) a[i] = rnd(0, n - 1);
        vvll pos(n);
        rep(i, n) pos[a[i]].pub(i);
        vector<array<ll, 2>> lst, lst2;
        vector<array<ll, 3>> lst3;
        rep(l, n) rep(r, l + 1, n) if (a[l] > a[r]) lst.push_back({l, a[r]}), lst2.push_back({l, -a[r]}), lst3.push_back({l, a[r], -r});
        sort(all(lst)), sort(all(lst2)), sort(all(lst3));
        vll k(Q);
        rep(q, Q) k[q] = rnd(1, (ll)lst.size() + 2);
#include "pattern/kth_lex_1.inc"
        rep(q, Q)
        {
            if (k[q] > (ll)lst.size())
            {
                if (al[q] != -1 || av[q] != -1)
                    fail("kth none");
                continue;
            }
            if (al[q] != lst[k[q] - 1][0] || av[q] != lst[k[q] - 1][1])
                fail("kth pair");
        }
        {
            BIT bit(n);
            for (ll l = n - 1; l >= 0; l--)
            {
                for (ll q : qs[l])
                {
                    if (bit.lower_bound(s[l + 1] - k[q] + 1) != -lst2[k[q] - 1][1] || l != lst2[k[q] - 1][0])
                        fail("kth desc");
                    ll v = av[q], t = k[q] - s[l] - bit.pre(av[q]);
                    if ((ll)pos[v][pos[v].size() - t] != -lst3[k[q] - 1][2])
                        fail("kth r");
                }
                vll big;
                rep(r, l + 1, n) if (a[r] > a[l]) big.pub(a[r]);
                sort(all(big));
                if (bit.prod(a[l] + 1, n) != (ll)big.size())
                    fail("kth big cnt");
                rep(j, 1, big.size() + 1) if (bit.lower_bound(j + bit.pre(a[l] + 1)) != big[j - 1]) fail("kth big");
                bit.add(a[l], 1);
            }
        }
    }
    cout << "ok fill_count" << lf;
    return 0;
}
