#include "graph/tree.h"
mt19937_64 rng(21);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cerr << "NG " << s << endl;
    exit(1);
}
const ll P = 1000000007;
int main()
{
    rep(it, 3000)
    {
        {
            ll n = rnd(1, 7);
            vvll d(n, vll(n));
            rep(i, n) rep(j, n) d[i][j] = i == j ? 0 : rnd(1, 20);
            vll p(n);
            iota(all(p), 0);
            ll e = INF;
            do
            {
                ll c = 0;
                rep(i, n) c += d[p[i]][p[(i + 1) % n]];
                e = min(e, c);
            } while (next_permutation(p.begin() + 1, p.end()));
            {
#include "pattern/bit_dp_0.inc"
                if (ans != e)
                    fail("bit_dp tsp");
            }
            vvll ok(n, vll(n));
            rep(i, n) rep(j, n) ok[i][j] = rnd(0, 2) > 0;
            iota(all(p), 0);
            ll e2 = 0;
            do
            {
                bool f = true;
                rep(i, n) if (!ok[i][p[i]]) f = false;
                e2 += f;
            } while (next_permutation(all(p)));
            {
#include "pattern/bit_dp_1.inc"
                if (ans != e2 % P)
                    fail("bit_dp match");
            }
        }
        {
            ll N = rnd(0, 3000), D = rnd(1, 7), e = 0;
            rep(x, N + 1)
            {
                ll t = 0;
                for (ll y = x; y > 0; y /= 10)
                    t += y % 10;
                e += t % D == 0;
            }
            string s = to_string(N);
#include "pattern/digit_dp_0.inc"
            if (ans != e)
                fail("digit_dp");
        }
        {
            ll n = rnd(1, 7);
            vll a(n);
            rep(i, n) a[i] = rnd(1, 20);
            auto f = [&](auto &&f, vll v) -> ll
            {
                if (v.size() == 1)
                    return 0;
                ll best = INF;
                rep(i, (ll)v.size() - 1)
                {
                    vll u = v;
                    u[i] += u[i + 1];
                    u.erase(u.begin() + i + 1);
                    best = min(best, f(f, u) + u[i]);
                }
                return best;
            };
            ll e = f(f, a);
#include "pattern/interval_dp_0.inc"
            if (ans != e)
                fail("interval_dp");
        }
        {
            ll n = rnd(0, 10), W = rnd(0, 30);
            vll w(n), v(n);
            rep(i, n) w[i] = rnd(0, 10), v[i] = rnd(0, 20);
            ll e = 0;
            rep(bit, 1LL << n)
            {
                ll sw = 0, sv = 0;
                rep(i, n) if (bit >> i & 1) sw += w[i], sv += v[i];
                if (sw <= W)
                    e = max(e, sv);
            }
            {
#include "pattern/knapsack_0.inc"
                if (ans != e)
                    fail("knapsack 01");
            }
            {
#include "pattern/knapsack_1.inc"
                if (ans != e)
                    fail("knapsack value");
            }
            {
                rep(i, n) w[i] = max(w[i], 1LL);
                vll un(W + 1, 0);
                rep(j, 1, W + 1) rep(i, n) if (j >= w[i]) un[j] = max(un[j], un[j - w[i]] + v[i]);
                rep(j, 1, W + 1) un[j] = max(un[j], un[j - 1]);
                vll dp(W + 1, 0);
                rep(i, n)
                    rep(j, w[i], W + 1)
                        chmax(dp[j], dp[j - w[i]] + v[i]);
                if (dp[W] != un[W])
                    fail("knapsack unbounded");
            }
        }
        {
            ll n = rnd(1, 8);
            vll a(n, 1);
            rep(i, n - 1) a[i] = rnd(1, n - 1 - i);
            vld e(n, 0);
            rep(z, 3000) for (ll i = n - 2; i >= 0; i--)
            {
                ld s = 0;
                rep(k, 0, a[i] + 1) s += e[i + k];
                e[i] = 1 + s / (a[i] + 1);
            }
#include "pattern/expect_dp_0.inc"
            if (fabsl(ans - e[0]) > 1e-6)
                fail("expect_dp");
        }
        {
            ll n = rnd(0, 12), k = rnd(0, 12);
            vll a(n);
            rep(i, n) a[i] = rnd(0, it % 2 ? 6 : 15);
            ll ec = 0, eb = 0;
            rep(l, n)
            {
                ll s = 0;
                rep(r, l, n)
                {
                    s += a[r];
                    if (s <= k)
                        ec++, eb = max(eb, r - l + 1);
                }
            }
#include "pattern/two_pointers_0.inc"
            if (cnt != ec || best != eb)
                fail("two_pointers");
        }
        {
            ll n = rnd(0, 12), t = rnd(0, 100);
            vll a(n);
            rep(i, n) a[i] = rnd(0, 30);
            ll e = 0;
            rep(bit, 1LL << n)
            {
                ll s = 0;
                rep(i, n) if (bit >> i & 1) s += a[i];
                if (s <= t)
                    e = max(e, s);
            }
#include "pattern/half_enum_0.inc"
            if (ans != e)
                fail("half_enum");
        }
        {
            ll n = rnd(1, 9);
            vll a(n);
            rep(i, n) a[i] = rnd(-20, 20);
            ll e = 0;
            rep(i, n) rep(j, i + 1, n) e += abs(a[i] - a[j]);
            {
#include "pattern/contribution_0.inc"
                if (ans != e)
                    fail("contribution abs");
            }
            vvll g(n);
            rep(i, 1, n)
            {
                ll p = rnd(0, i - 1);
                g[i].pub(p);
                g[p].pub(i);
            }
            Tree t(g, rnd(0, n - 1));
            ll e2 = 0;
            rep(u, n) rep(v, u + 1, n) e2 += t.dist(u, v);
            {
#include "pattern/contribution_1.inc"
                if (ans != e2)
                    fail("contribution tree");
            }
        }
    }
    cout << "ok dp snippets" << lf;
}
