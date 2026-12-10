#include "ds/bit.h"
#include "math/mpow.h"
const ll P = 998244353;
mt19937_64 rng(31);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
bool geo(ll m, ll a, ll b, ll c, ll d)
{
    auto pt = [&](ll i)
    {
        long double th = 2 * acosl(-1.0L) * i / m;
        return make_pair(cosl(th), sinl(th));
    };
    auto cr = [&](pair<long double, long double> o, pair<long double, long double> x, pair<long double, long double> y)
    {
        return (x.first - o.first) * (y.second - o.second) - (x.second - o.second) * (y.first - o.first);
    };
    auto A = pt(a), B = pt(b), C = pt(c), D = pt(d);
    return cr(A, B, C) * cr(A, B, D) < 0 && cr(C, D, A) * cr(C, D, B) < 0;
}
int main()
{
    rep(m, 4, 10)
    {
#include "pattern/circular_2.inc"
        rep(a, m) rep(b, a + 1, m) rep(c, m) rep(d, m)
        {
            if (c == d || c == a || c == b || d == a || d == b) continue;
            if (crs(a, b, c, d) != geo(m, a, b, c, d))
            {
                cout << "NG crs " << m << " " << a << " " << b << " " << c << " " << d << endl;
                return 1;
            }
        }
    }
    rep(it, 4000)
    {
        ll m = rnd(2, 14);
        vll pm(m);
        iota(pm.begin(), pm.end(), 0LL);
        shuffle(pm.begin(), pm.end(), rng);
        ll k = rnd(0, (m - 2) / 2);
        vll a(k), b(k);
        rep(i, k)
        {
            a[i] = pm[2 * i], b[i] = pm[2 * i + 1];
            if (a[i] > b[i]) swap(a[i], b[i]);
        }
        vll rest(pm.begin() + 2 * k, pm.end());
        ll q = rnd(0, 6);
        vll c(q), d(q);
        rep(j, q)
        {
            ll x = rnd(0, (ll)rest.size() - 1), y = rnd(0, (ll)rest.size() - 2);
            if (y >= x) y++;
            c[j] = min(rest[x], rest[y]), d[j] = max(rest[x], rest[y]);
        }
        {
#include "pattern/circular_3.inc"
            rep(j, q)
            {
                ll br = 0;
                rep(i, k) br += geo(m, a[i], b[i], c[j], d[j]);
                if (br != ans[j])
                {
                    cout << "NG chord count " << br << " " << ans[j] << endl;
                    return 1;
                }
            }
        }
    }
    rep(it, 4000)
    {
        ll m = rnd(2, 16);
        vll pm(m);
        iota(pm.begin(), pm.end(), 0LL);
        shuffle(pm.begin(), pm.end(), rng);
        ll mode = rnd(0, 1);
        vpll cur;
#include "pattern/circular_4.inc"
        rep(i, m / 2)
        {
            ll c = pm[2 * i], d = pm[2 * i + 1];
            if (c > d) swap(c, d);
            bool br = true;
            for (auto [x, y] : cur)
                if (geo(m, x, y, c, d)) br = false;
            if (br != ok(c, d))
            {
                cout << "NG chord online" << endl;
                return 1;
            }
            if (mode == 0 || br) put(c, d), cur.push_back({c, d});
        }
    }
    rep(it, 4000)
    {
        ll n = rnd(1, 9), m = rnd(0, 6);
        vll l(m), r(m), x(m), y(m), br(n, 0);
        rep(i, m)
        {
            l[i] = rnd(0, n), r[i] = rnd(l[i], n), x[i] = rnd(-5, 5), y[i] = rnd(-3, 3);
            rep(j, l[i], r[i]) br[j] += x[i] + y[i] * (j - l[i]);
        }
#include "pattern/imos_1.inc"
        rep(j, n) if (d[j] != br[j])
        {
            cout << "NG imos2" << endl;
            return 1;
        }
    }
    rep(it, 4000)
    {
        ll n = rnd(1, 9);
        vll a(n);
        rep(i, n) a[i] = rnd(-4, 4);
        {
#include "pattern/monotone_stack_0.inc"
#include "pattern/monotone_stack_1.inc"
            rep(k, 1, n + 1)
            {
                ll br = 0;
                rep(i, n - k + 1) br += *min_element(a.begin() + i, a.begin() + i + k);
                if (br != d[k])
                {
                    cout << "NG len min " << n << " " << k << " " << br << " " << d[k] << endl;
                    return 1;
                }
            }
        }
        {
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
                ll br = 0;
                rep(i, n - k + 1) br += *max_element(a.begin() + i, a.begin() + i + k);
                if (br != d[k])
                {
                    cout << "NG len max" << endl;
                    return 1;
                }
            }
        }
    }
    rep(it, 3000)
    {
        ll h = rnd(1, 5), w = rnd(1, 5);
        vs s(h, string(w, '.'));
        rep(i, h) rep(j, w) if (rnd(0, 3) == 0) s[i][j] = '#';
#include "pattern/monotone_stack_2.inc"
        ll b1 = 0, b2 = 0;
        rep(i1, h) rep(i2, i1, h) rep(j1, w) rep(j2, j1, w)
        {
            bool f = true;
            rep(i, i1, i2 + 1) rep(j, j1, j2 + 1) if (s[i][j] != '.') f = false;
            if (f) b2++, b1 = max(b1, (i2 - i1 + 1) * (j2 - j1 + 1));
        }
        if (b1 != best || b2 != cnt)
        {
            cout << "NG rect " << b1 << " " << best << " " << b2 << " " << cnt << endl;
            return 1;
        }
    }
    rep(it, 4000)
    {
        ll n = rnd(1, 10);
        vll a(n);
        rep(i, n) a[i] = rnd(1, it % 2 ? 4 : 100);
#include "pattern/monotone_stack_3.inc"
        vll bl(n, -1), bc(n, -1), bd(n, 0);
        auto go = [&](auto&& go, ll l, ll r) -> ll
        {
            if (l >= r) return -1;
            ll m = max_element(a.begin() + l, a.begin() + r) - a.begin();
            bl[m] = go(go, l, m), bc[m] = go(go, m + 1, r);
            for (ll c : {bl[m], bc[m]}) if (c != -1) bd[m] = max(bd[m], bd[c] + abs(m - c));
            return m;
        };
        ll br = go(go, 0, n);
        if (br != rt || bl != lc || bc != rc || bd != dp || (ll)od.size() != n)
        {
            cout << "NG cartesian" << endl;
            return 1;
        }
    }
    auto binv = [&](const vll& v)
    {
        ll z = 0;
        rep(i, v.size()) rep(j, i + 1, v.size()) z += v[i] > v[j];
        return z;
    };
    rep(it, 4000)
    {
        ll n = rnd(1, 9), m = rnd(1, 6);
        vll a(n);
        rep(i, n) a[i] = rnd(0, m - 1);
#include "pattern/value_index_0.inc"
#include "pattern/value_index_2.inc"
        rep(k, m)
        {
            vll b(n);
            rep(i, n) b[i] = (a[i] + k) % m;
            if (binv(b) != res[k])
            {
                cout << "NG rot inv" << endl;
                return 1;
            }
        }
        vll pm(n);
        iota(pm.begin(), pm.end(), 0LL);
        shuffle(pm.begin(), pm.end(), rng);
        ll iv = binv(pm);
        rep(z, n)
        {
            ll v = pm[0];
            iv += (n - 1 - v) - v;
            rotate(pm.begin(), pm.begin() + 1, pm.end());
            if (iv != binv(pm))
            {
                cout << "NG shift inv" << endl;
                return 1;
            }
        }
        vll b = a;
        iv = binv(b);
        rep(z, n)
        {
            ll v = b[0], sm = 0, bg = 0;
            rep(i, n) sm += b[i] < v, bg += b[i] > v;
            iv += bg - sm;
            rotate(b.begin(), b.begin() + 1, b.end());
            if (iv != binv(b))
            {
                cout << "NG shift inv dup" << endl;
                return 1;
            }
        }
    }
    rep(it, 6000)
    {
        ll n = rnd(1, 5), x = rnd(0, 3);
        vll lo(n), hi(n);
        rep(i, n) lo[i] = rnd(0, 5), hi[i] = rnd(-1, 5);
#include "pattern/answer_bsearch_5.inc"
        bool br = false;
        vll v(n);
        auto go = [&](auto&& go, ll i) -> void
        {
            if (i == n)
            {
                br = true;
                return;
            }
            rep(c, lo[i], hi[i] + 1)
            {
                if (i > 0 && abs(c - v[i - 1]) > x) continue;
                v[i] = c;
                go(go, i + 1);
            }
        };
        go(go, 0);
        if (br != can)
        {
            cout << "NG range chain" << endl;
            return 1;
        }
    }
    rep(n, 1, 9) rep(m, 1, 4)
    {
#include "pattern/burnside_0.inc"
        ll tot = 1;
        rep(i, n) tot *= m;
        set<vll> s1, s2, s3;
        rep(x, tot)
        {
            vll c(n);
            ll y = x;
            rep(i, n) c[i] = y % m, y /= m;
            vll b1 = c, b2 = c, r = c;
            reverse(r.begin(), r.end());
            rep(k, n)
            {
                rotate(c.begin(), c.begin() + 1, c.end());
                rotate(r.begin(), r.begin() + 1, r.end());
                b1 = min(b1, c);
                b2 = min({b2, c, r});
            }
            s1.insert(b1), s2.insert(b2);
            bool df = true;
            rep(i, n) if (c[i] == c[(i + 1) % n]) df = false;
            if (df) s3.insert(b1);
        }
        ll a2 = 0, a3 = 0;
        auto f3 = [&](ll d)
        {
            ll z = 0, td = 1;
            rep(i, d) td *= m;
            rep(x, td)
            {
                vll c(n);
                ll y = x;
                rep(i, d) c[i] = y % m, y /= m;
                rep(i, d, n) c[i] = c[i - d];
                bool df = true;
                rep(i, n) if (c[i] == c[(i + 1) % n]) df = false;
                z += df;
            }
            return z;
        };
        rep(d, 1, n + 1) if (n % d == 0) a2 += phi(n / d) * f(d), a3 += phi(n / d) * f3(d);
        ll rv = 0;
        if (n % 2 == 1)
            rv = n * mpow(m, (n + 1) / 2, P);
        else
            rv = n / 2 * (mpow(m, n / 2 + 1, P) + mpow(m, n / 2, P));
        if (ans != (ll)s1.size() || (a2 + rv) % (2 * n) != 0 || (a2 + rv) / (2 * n) != (ll)s2.size() || a3 % n != 0 || a3 / n != (ll)s3.size())
        {
            cout << "NG burnside " << n << " " << m << " " << ans << " " << s1.size() << " " << (a2 + rv) / (2 * n) << " " << s2.size() << " " << a3 / n << " " << s3.size() << endl;
            return 1;
        }
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 7), m = n + 1;
        vll a(n);
        if (it % 2)
        {
            iota(a.begin(), a.end(), 1LL);
            shuffle(a.begin(), a.end(), rng);
        }
        else
            rep(i, n) a[i] = rnd(0, m - 1);
#include "pattern/value_index_3.inc"
        rep(i, n)
        {
            ll x = 0, y = 0;
            rep(j, i) x += a[j] < a[i];
            rep(j, i + 1, n) y += a[j] < a[i];
            if (x != lw[i] || y != rw[i])
            {
                cout << "NG lw rw" << endl;
                return 1;
            }
        }
        if (it % 2)
        {
            set<vll> ss;
            rep(l, n) rep(r, l, n) rep(b, 1, n + 1)
            {
                vll c;
                rep(i, l, r + 1) if (a[i] <= b) c.pub(i);
                if (!c.empty()) ss.insert(c);
            }
            ll z = 0;
            rep(i, n) z += (lw[i] + 1) * (rw[i] + 1);
            if (z != (ll)ss.size())
            {
                cout << "NG star sets " << z << " " << ss.size() << endl;
                return 1;
            }
        }
    }
    cout << "ok snippets fix_seq" << lf;
}
