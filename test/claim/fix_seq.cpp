#include "ds/bit.h"
#include "math/mpow.h"
const ll P = 998244353;
mt19937_64 rng(77);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string& s)
{
    cout << "NG " << s << endl;
    exit(1);
}
int main()
{
    rep(it, 3000)
    {
        ll n = rnd(2, 5), X = rnd(1, 3);
        vll U(n), D(n);
        rep(i, n) U[i] = rnd(1, 5), D[i] = rnd(1, 5);
        auto f = [&](ll h) -> bool
        {
            vll lo(n), hi(n);
            rep(i, n) lo[i] = max(0LL, h - D[i]), hi[i] = min(U[i], h);
            ll x = X;
#include "pattern/answer_bsearch_5.inc"
            return can;
        };
        ll mn = INF, tot = 0;
        rep(i, n) mn = min(mn, U[i] + D[i]), tot += U[i] + D[i];
        ll ok = 0, ng = mn + 1;
        while (abs(ok - ng) > 1)
        {
            ll mid = (ok + ng) / 2;
            if (f(mid))
                ok = mid;
            else
                ng = mid;
        }
        ll best = INF;
        rep(h, 0, mn + 1)
        {
            bool fd = false;
            vll u(n);
            auto go = [&](auto&& go, ll i) -> void
            {
                if (fd) return;
                if (i == n)
                {
                    fd = true;
                    return;
                }
                rep(c, 0, U[i] + 1)
                {
                    if (h - c < 0 || h - c > D[i]) continue;
                    if (i > 0 && abs(c - u[i - 1]) > X) continue;
                    u[i] = c;
                    go(go, i + 1);
                }
            };
            go(go, 0);
            if (fd) best = min(best, tot - n * h);
        }
        if (best != tot - n * ok) fail("bsearch teeth");
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 8);
        vll a(n);
        rep(i, n) a[i] = rnd(0, 4);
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
#include "pattern/monotone_stack_1.inc"
        rep(k, 1, n + 1)
        {
            ll z = 0;
            rep(l, 0, n - k + 1) z += *max_element(a.begin() + l, a.begin() + l + k);
            if (z != d[k]) fail("max per length");
        }
    }
    rep(it, 3000)
    {
        ll h = rnd(1, 5), w = rnd(1, 5), K = rnd(1, h * w);
        vector<string> s(h, string(w, '.'));
        rep(i, h) rep(j, w) if (rnd(0, 4) == 0) s[i][j] = '#';
        vll g0(w + 1, 0), g1(w + 1, 0);
        rep(d, 1, w + 1) g0[d] = g0[d - 1] + K / d, g1[d] = g1[d - 1] + d * (K / d);
        auto tri = [&](ll x) { return x * (x + 1) / 2; };
        auto part = [&](ll l, ll r, ll al, ll be, ll v) -> ll
        {
            if (l > r) return 0;
            ll t = K / v, z = 0, m1 = min(r, t), l2 = max(l, t + 1);
            if (l <= m1) z += v * (al * (m1 - l + 1) + be * (tri(m1) - tri(l - 1)));
            if (l2 <= r) z += al * (g0[r] - g0[l2 - 1]) + be * (g1[r] - g1[l2 - 1]);
            return z;
        };
        vll a(w, 0);
        ll cnt = 0;
        rep(i, h)
        {
            rep(j, w) a[j] = (s[i][j] == '.' ? a[j] + 1 : 0);
            vll L(w, -1), R(w, w), st;
            rep(j, w)
            {
                while (!st.empty() && a[st.back()] >= a[j])
                {
                    R[st.back()] = j;
                    st.pob();
                }
                if (!st.empty())
                    L[j] = st.back();
                st.pub(j);
            }
            rep(j, w)
            {
                if (a[j] == 0) continue;
                ll sm = min(j - L[j], R[j] - j), b = max(j - L[j], R[j] - j);
                cnt += part(1, sm, 0, 1, a[j]);
                cnt += part(sm + 1, b, sm, 0, a[j]);
                cnt += part(b + 1, sm + b - 1, sm + b, -1, a[j]);
            }
        }
        ll br = 0;
        rep(i1, h) rep(i2, i1, h) rep(j1, w) rep(j2, j1, w)
        {
            if ((i2 - i1 + 1) * (j2 - j1 + 1) > K) continue;
            bool good = true;
            rep(i, i1, i2 + 1) rep(j, j1, j2 + 1) if (s[i][j] != '.') good = false;
            br += good;
        }
        if (br != cnt) fail("rect area limit");
    }
    rep(it, 400)
    {
        ll U = rnd(2, 40), N = rnd(1, 4);
        vll bv(N), c(U + 1, 0);
        rep(i, N) bv[i] = rnd(2, U), c[bv[i]]++;
        ll mx = 1;
        while ((1LL << (mx + 1)) <= U) mx++;
        vvll g(mx + 1, vll(U + 1, 0));
        g[0][1] = 1;
        rep(j, mx) rep(i, 1, U + 1) if (g[j][i]) for (ll v = 2; i * v <= U; v++) g[j + 1][i * v] = (g[j + 1][i * v] + g[j][i] * c[v]) % P;
        auto phi = [&](ll x)
        {
            ll z = x;
            for (ll q = 2; q * q <= x; q++)
                if (x % q == 0)
                {
                    z = z / q * (q - 1);
                    while (x % q == 0) x /= q;
                }
            if (x > 1)
                z = z / x * (x - 1);
            return z;
        };
        vll ans(U + 1, 0);
        rep(n, 1, mx + 1)
        {
            ll iv = mpow(n % P, P - 2, P);
            rep(d, 1, n + 1)
            {
                if (n % d != 0) continue;
                ll r = n / d, ph = phi(r) % P;
                rep(y, 2, U + 1)
                {
                    ll z = 1;
                    rep(t, r)
                    {
                        z *= y;
                        if (z > U) break;
                    }
                    if (z > U) break;
                    ans[z] = (ans[z] + ph * g[d][y] % P * iv) % P;
                }
            }
        }
        vll br(U + 1, 0), sq;
        auto go = [&](auto&& go, ll pr) -> void
        {
            if (!sq.empty())
            {
                bool cn = true;
                vll t = sq;
                rep(k, 1, (ll)sq.size())
                {
                    rotate(t.begin(), t.begin() + 1, t.end());
                    if (t < sq) cn = false;
                }
                if (cn) br[pr]++;
            }
            rep(i, N)
            {
                if (pr * bv[i] > U) continue;
                sq.pub(i);
                go(go, pr * bv[i]);
                sq.pob();
            }
        };
        go(go, 1);
        rep(x, 2, U + 1) if (br[x] % P != ans[x]) fail("necklace product");
    }
    rep(it, 3000)
    {
        ll m = rnd(4, 12);
        BIT bit(m);
        vpll cur;
        rep(z, 12)
        {
            ll c = rnd(0, m - 2), d = rnd(c + 1, m - 1);
            bool dup = false, cr = false;
            for (auto [a, b] : cur)
            {
                if (a == c || a == d || b == c || b == d) dup = true;
                if ((a < c && c < b) != (a < d && d < b)) cr = true;
            }
            if (dup) continue;
            ll sm = 0, mn = 0;
            rep(i, c + 1, d)
            {
                sm += bit.prod(i, i + 1);
                mn = min(mn, sm);
            }
            if ((sm == 0 && mn >= 0) != !cr) fail("bracket chord");
            if (!cr)
            {
                bit.add(c, 1);
                bit.add(d, -1);
                cur.pub({c, d});
            }
        }
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 8);
        vll a(n);
        rep(i, n) a[i] = rnd(0, 3);
        rep(mode, 2)
        {
            vll lc(n, -1), rc(n, -1), st;
            rep(i, n)
            {
                ll z = -1;
                while (!st.empty() && (mode == 0 ? a[st.back()] < a[i] : a[st.back()] > a[i]))
                {
                    z = st.back();
                    st.pob();
                }
                lc[i] = z;
                if (!st.empty())
                    rc[st.back()] = i;
                st.pub(i);
            }
            ll rt = st[0];
            auto top = [&](ll l, ll r) -> ll
            {
                if (l >= r) return -1;
                ll z = l;
                rep(i, l, r) if (mode == 0 ? a[i] > a[z] : a[i] < a[z]) z = i;
                return z;
            };
            auto go = [&](auto&& go, ll v, ll l, ll r) -> void
            {
                if (v != top(l, r)) fail("cartesian");
                if (v == -1) return;
                go(go, lc[v], l, v);
                go(go, rc[v], v + 1, r);
            };
            go(go, rt, 0, n);
        }
    }
    cout << "ok" << endl;
}
