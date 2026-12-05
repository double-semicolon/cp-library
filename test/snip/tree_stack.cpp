#include "graph/tree.h"
#include "math/extgcd.h"
mt19937_64 rng(91);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
const ll P = 998244353;
void t_pos()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 12), m = rnd(1, 5);
        vll a(n);
        rep(i, n) a[i] = rnd(0, m - 1);
#include "pattern/pos_list_0.inc"
        rep(x, m) rep(l, n + 1) rep(r, l, n + 1)
        {
            ll c = 0;
            rep(i, l, r) if (a[i] == x) c++;
            if (cnt(x, l, r) != c)
                fail("pos cnt");
            ll best = max(0LL, cnt(x, l, r));
            (void)best;
        }
        rep(x, m) rep(p, n + 1)
        {
            ll e = -1;
            rep(i, p, n) if (a[i] == x)
            {
                e = i;
                break;
            }
            auto it2 = lower_bound(all(pos[x]), p);
            if (it2 == pos[x].end() ? e != -1 : *it2 != e)
                fail("pos next");
        }
    }
}
void t_fg()
{
    rep(it, 5000)
    {
        ll n = rnd(1, 8);
        vll to(n), cst(n);
        rep(i, n)
        {
            to[i] = rnd(0, n - 1);
            if (it % 2 && n >= 2)
                while (to[i] == i) to[i] = rnd(0, n - 1);
            cst[i] = rnd(1, 9);
        }
#include "pattern/functional_graph_0.inc"
#include "pattern/functional_graph_1.inc"
        vll bon(n, 0), bval(n, 0);
        rep(v, n)
        {
            ll u = to[v];
            rep(k, n + 1)
            {
                if (u == v)
                    bon[v] = 1;
                u = to[u];
            }
            set<ll> seen;
            for (u = v; !seen.count(u); u = to[u]) seen.insert(u);
            bval[v] = seen.size();
        }
        if (on != bon || val != bval)
            fail("fg on val");
        vll c2(n, 0);
        for (auto &c : cyc)
        {
            ll L = c.size();
            rep(i, L)
            {
                if (to[c[i]] != c[(i + 1) % L] || !bon[c[i]])
                    fail("fg cyc");
                c2[c[i]]++;
            }
        }
        rep(v, n) if (c2[v] != bon[v]) fail("fg cover");
        if ((ll)ord.size() != n)
            fail("fg ord size");
        vll ps(n);
        rep(i, n) ps[ord[i]] = i;
        rep(v, n) if (!on[v] && ps[to[v]] >= ps[v]) fail("fg ord");
        if (it % 2 && n >= 2 && n <= 7)
        {
            ll mine = 0;
            for (auto &c : cyc)
            {
                ll mn = INF;
                for (ll v : c) mn = min(mn, cst[v]);
                mine += mn;
            }
            vll p(n);
            iota(all(p), 0);
            ll best = INF;
            do
            {
                vll at(n);
                rep(i, n) at[p[i]] = i;
                ll s = 0;
                rep(i, n) if (at[to[i]] < at[i]) s += cst[i];
                best = min(best, s);
            } while (next_permutation(all(p)));
            if (mine != best)
                fail("fg anguish");
        }
    }
}
void t_tree()
{
    rep(it, 3000)
    {
        ll N = rnd(1, 9), one = it % 2;
        ll n = N + one;
        vvll g(n);
        rep(i, 1, N)
        {
            ll j = rnd(0, i - 1);
            g[i + one].pub(j + one);
            g[j + one].pub(i + one);
        }
        Tree t(g, one);
        vll a(n);
        rep(i, n) a[i] = rnd(1, 9);
        {
#include "src/graph/tree_1.inc"
            rep(v, one, n) if (dp[v] != t.sz[v]) fail("tree collect");
#include "src/graph/tree_2.inc"
            rep(v, one, n)
            {
                ll s = 0;
                for (ll u = v; u != -1; u = t.par[u]) s += t.sz[u];
                if (dp[v] != s)
                    fail("tree distribute");
            }
        }
        {
#include "src/graph/tree_3.inc"
            rep(v, one, n)
            {
                multiset<ll> x, y;
                rep(i, t.in[v], t.out[v]) x.insert(b[i]);
                rep(u, one, n) if (t.in_sub(v, u)) y.insert(a[u]);
                if (x != y)
                    fail("tree b");
            }
            vvll pos(n);
            for (ll u : t.ord) pos[t.dep[u]].pub(t.in[u]);
            auto cnt = [&](ll x, ll l, ll r) -> ll
            {
                return lower_bound(all(pos[x]), r) - lower_bound(all(pos[x]), l);
            };
            rep(v, one, n) rep(d, n)
            {
                ll c = 0;
                rep(u, one, n) if (t.in_sub(v, u) && t.dep[u] == d) c++;
                if (cnt(d, t.in[v], t.out[v]) != c)
                    fail("count descendants");
            }
        }
        if (!one)
        {
            {
#include "pattern/tree_dp_0.inc"
                ll c = 0;
                rep(mk, 1LL << n)
                {
                    bool ok = true;
                    rep(u, n) for (ll w : g[u]) if ((mk >> u & 1) && (mk >> w & 1)) ok = false;
                    if (ok)
                        c++;
                }
                if (ans != c % P)
                    fail("tree dp indep");
            }
            {
#include "pattern/tree_dp_1.inc"
                ll s = 0;
                rep(u, n) rep(w, u + 1, n) s += t.dist(u, w);
                if (tot != s)
                    fail("tree dp dist");
            }
        }
    }
}
void t_ms()
{
    rep(it, 5000)
    {
        ll n = rnd(1, 10);
        vll a(n);
        rep(i, n) a[i] = rnd(1, 5);
        {
#include "pattern/monotone_stack_0.inc"
            ll s1 = 0, s2 = 0, r1 = 0, r2 = 0;
            rep(i, n)
            {
                ll bl = -1, br = n;
                for (ll j = i - 1; j >= 0; j--)
                    if (a[j] < a[i])
                    {
                        bl = j;
                        break;
                    }
                rep(j, i + 1, n) if (a[j] <= a[i])
                {
                    br = j;
                    break;
                }
                if (L[i] != bl || R[i] != br)
                    fail("ms LR");
                s1 += a[i] * (i - L[i]) * (R[i] - i);
                r1 = max(r1, a[i] * (R[i] - L[i] - 1));
            }
            rep(l, n) rep(r, l, n)
            {
                ll mn = INF;
                rep(i, l, r + 1) mn = min(mn, a[i]);
                s2 += mn;
                r2 = max(r2, mn * (r - l + 1));
            }
            if (s1 != s2 || r1 != r2)
                fail("ms sum rect");
        }
        {
            vll p(n);
            iota(all(p), 1);
            shuffle(all(p), rng);
            a = p;
vll L(n, -1), R(n, n), st;
rep(i, n)
{
    while (!st.empty() && a[st.back()] <= a[i])
    {
        R[st.back()] = i;
        st.pob();
    }
    if (!st.empty())
        L[i] = st.back();
    st.pub(i);
}
            vll im(n + 1, 0);
            rep(j, n)
            {
                ll lo = max(L[j], 0LL);
                if (lo < j)
                {
                    im[lo]++;
                    im[j]--;
                }
            }
            rep(i, n) im[i + 1] += im[i];
            rep(i, n)
            {
                ll c = 0;
                rep(j, i + 1, n)
                {
                    bool ok = true;
                    rep(k, i + 1, j) if (a[k] > a[j]) ok = false;
                    if (ok)
                        c++;
                }
                if (im[i] != c)
                    fail("ms buildings");
            }
        }
    }
}
void t_eg()
{
    rep(it, 20000)
    {
        ll a = rnd(-50, 50), b = rnd(-50, 50), m = rnd(1, 40), r1 = rnd(-5, 40), m1 = rnd(1, 30), r2 = rnd(-5, 40), m2 = rnd(1, 30);
#include "src/math/extgcd_0.inc"
        if (a * x + b * y != g || (iv != -1 && ((a * iv - 1) % m + m) % m != 0) || (t != -1 && ((a * t - b) % m + m) % m != 0))
            fail("eg card");
        if (r != -1 && ((r - r1) % m1 != 0 || (r - r2) % m2 != 0 || l != lcm(m1, m2)))
            fail("eg card crt");
        ll n = rnd(2, 40), s = rnd(1, n - 1), k = rnd(1, 60);
        ll bt = -1, cur = s;
        rep(i, 1, n + 1)
        {
            cur = (cur + k) % n;
            if (cur == 0)
            {
                bt = i;
                break;
            }
        }
        if (lin_cong(k, -s, n) != bt)
            fail("throne");
        ll X = rnd(-50, 50), Y = rnd(-50, 50);
        if (X == 0 && Y == 0)
            continue;
        auto [g2, p2, q2] = ext_gcd(X, Y);
        bool any = false;
        rep(A, -120, 121) rep(B, -120, 121) if (abs(X * B - Y * A) == 2) any = true;
        if (2 % g2 != 0)
        {
            if (any)
                fail("s=1 none");
        }
        else
        {
            ll B = p2 * (2 / g2), A = -q2 * (2 / g2);
            if (abs(X * B - Y * A) != 2)
                fail("s=1");
        }
    }
}
int main()
{
    t_pos();
    t_fg();
    t_tree();
    t_ms();
    t_eg();
    cout << "ok snippets h" << lf;
    return 0;
}
