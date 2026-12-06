#include "ds/bit.h"
#include "graph/diameter.h"
#include "graph/tree.h"
#include "misc/compress.h"
mt19937_64 rng(61);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

void t_lists()
{
    rep(it, 4000)
    {
        ll n = rnd(1, 8);
        vvll ps(n);
        rep(i, n) ps[i] = {i};
#include "pattern/linked_list_1.inc"
        auto where = [&](ll v)
        {
            rep(i, (ll)ps.size()) rep(j, (ll)ps[i].size()) if (ps[i][j] == v) return pll{i, j};
            return pll{-1, -1};
        };
        rep(q, 20)
        {
            ll ty = rnd(0, 2);
            ll x = rnd(0, n - 1), y = rnd(0, n - 1);
            auto [px, ix] = where(x);
            auto [py, iy] = where(y);
            if (ty == 0)
            {
                cut(y);
                vll b(ps[py].begin() + iy, ps[py].end());
                ps[py].resize(iy);
                ps.pub(b);
            }
            else if (ty == 1)
            {
                if (px == py || iy != 0)
                    continue;
                x = ps[px].back();
                join(x, y);
                for (ll v : ps[py]) ps[px].pub(v);
                ps[py].clear();
            }
            else
            {
                if (px == py)
                    continue;
                x = ps[px].back();
                cut(y);
                join(x, y);
                vll b(ps[py].begin() + iy, ps[py].end());
                ps[py].resize(iy);
                for (ll v : b) ps[px].pub(v);
            }
            vll enx(n, -1), epv(n, -1);
            for (auto &p : ps) rep(j, (ll)p.size() - 1)
            {
                enx[p[j]] = p[j + 1];
                epv[p[j + 1]] = p[j];
            }
            if (enx != nx || epv != pv)
                fail("linked list cut join");
            ll heads = 0;
            rep(s, n) if (pv[s] == -1)
            {
                heads++;
                vll got;
                for (ll v = s; v != -1; v = nx[v]) got.pub(v);
                auto [p, i] = where(s);
                if (i != 0 || got != ps[p])
                    fail("linked list walk");
            }
            ll ne = 0;
            for (auto &p : ps) ne += !p.empty();
            if (heads != ne)
                fail("linked list heads");
        }
    }
}

void t_multi()
{
    rep(it, 6000)
    {
        ll m0 = rnd(1, 4), k = rnd(0, 5), x = rnd(1, 60);
        vll a(m0);
        rep(i, m0) a[i] = rnd(-5, 5);
        vll all_s;
        vll c(m0);
        auto rec = [&](auto &&self, ll i, ll left, ll s) -> void
        {
            if (i == m0 - 1)
            {
                all_s.pub(s + a[i] * left);
                return;
            }
            rep(j, left + 1) self(self, i + 1, left - j, s + a[i] * j);
        };
        rec(rec, 0, k, 0);
        sort(rall(all_s));
        vll ex(all_s.begin(), all_s.begin() + min<ll>(x, all_s.size()));
        vll a0 = a;
        {
#include "pattern/kth_enum_1.inc"
            if (res != ex)
                fail("kth multiset desc");
        }
        {
            a = a0;
            sort(all(a));
            ll n = a.size();
            priority_queue<array<ll, 3>, vector<array<ll, 3>>, greater<array<ll, 3>>> pq;
            pq.push({a[0] * k, 0, 1});
            vll res;
            while ((ll)res.size() < x && !pq.empty())
            {
                auto [v, m, t] = pq.top();
                pq.pop();
                res.pub(v);
                if (t < n && m < k)
                    pq.push({v - a[0] + a[t], m + 1, t});
                if (m > 0 && t + 1 < n)
                    pq.push({v - a[t] + a[t + 1], m, t + 1});
            }
            sort(all(all_s));
            vll ex2(all_s.begin(), all_s.begin() + min<ll>(x, all_s.size()));
            if (res != ex2)
                fail("kth multiset asc");
        }
    }
}

void t_valley()
{
    rep(it, 5000)
    {
        ll l = rnd(-5, 5), len = rnd(1, 12), r = l + len - 1;
        ll p = rnd(0, len - 1);
        vll v(len);
        v[p] = rnd(-20, 20);
        for (ll i = p - 1; i >= 0; i--) v[i] = v[i + 1] + rnd(1, 4);
        rep(i, p + 1, len) v[i] = v[i - 1] + rnd(0, 3);
        {
            auto f = [&](ll x) { return v[x - l]; };
#include "pattern/answer_bsearch_4.inc"
            if (hi != l + p)
                fail("valley min");
        }
        {
            auto f = [&](ll x) { return -v[x - l]; };
            ll lo = l - 1, hi = r;
            while (hi - lo > 1)
            {
                ll mid = (lo + hi) / 2;
                if (f(mid) >= f(mid + 1))
                    hi = mid;
                else
                    lo = mid;
            }
            if (hi != l + p)
                fail("mountain max");
        }
    }
    {
        vll v = {5, 5, 5, 5, 3};
        ll l = 0, r = 4;
        auto f = [&](ll x) { return v[x - l]; };
        ll lo = l - 1, hi = r;
        while (hi - lo > 1)
        {
            ll mid = (lo + hi) / 2;
            if (f(mid) <= f(mid + 1))
                hi = mid;
            else
                lo = mid;
        }
        if (hi == 4)
            fail("plateau should break");
    }
}

void t_ndsum()
{
    rep(it, 3000)
    {
        ll d = rnd(1, 4), b = rnd(1, 4);
        ll tot = 1;
        rep(k, d) tot *= b;
        vll f(tot), raw(tot);
        rep(i, tot) raw[i] = f[i] = rnd(-9, 9);
#include "pattern/cumsum_3.inc"
        rep(i, tot)
        {
            ll ex = 0;
            rep(j, tot)
            {
                bool in = true;
                rep(k, d) if (j / w[k] % b > i / w[k] % b) in = false;
                if (in)
                    ex += raw[j];
            }
            if (f[i] != ex)
                fail("nd cumsum build");
        }
        rep(q, 20)
        {
            vll lo(d), hi(d);
            bool rev = false;
            rep(k, d)
            {
                lo[k] = rnd(0, b), hi[k] = rnd(0, b);
                if (q % 4 != 0 && lo[k] > hi[k])
                    swap(lo[k], hi[k]);
                if (lo[k] > hi[k])
                    rev = true;
            }
            ll ex = 0;
            rep(j, tot)
            {
                bool in = true;
                rep(k, d)
                {
                    ll c = j / w[k] % b;
                    if (c < lo[k] || c >= hi[k])
                        in = false;
                }
                if (in)
                    ex += raw[j];
            }
#include "pattern/cumsum_4.inc"
            if (!rev && res != ex)
                fail("nd cumsum query");
        }
    }
}

void t_polygon()
{
    auto cr = [&](pll a, pll b, pll c) -> ll
    {
        return (b.first - a.first) * (c.second - a.second) - (b.second - a.second) * (c.first - a.first);
    };
    ll done = 0;
    rep(it, 6000)
    {
        ll m = rnd(3, 12), R = it % 2 ? 6 : 1000;
        vpll pts(m);
        rep(i, m) pts[i] = {rnd(-R, R), rnd(-R, R)};
        sort(all(pts));
        pts.erase(unique(all(pts)), pts.end());
        vpll hull;
        rep(ph, 2)
        {
            ll st = hull.size();
            for (auto &q : pts)
            {
                while ((ll)hull.size() >= st + 2 && cr(hull[hull.size() - 2], hull.back(), q) <= 0)
                    hull.pob();
                hull.pub(q);
            }
            hull.pob();
            reverse(all(pts));
        }
        if ((ll)hull.size() < 3)
            continue;
        done++;
        vpll p = hull;
        if (it % 3 == 0)
            reverse(all(p));
        ll n = p.size();
        ld ar = 0, ex_x = 0, ex_y = 0;
        ll ar2 = 0;
        rep(i, 1, n - 1)
        {
            ll c = abs(cr(p[0], p[i], p[i + 1]));
            ar2 += c;
            ar += c;
            ex_x += (ld)c * (p[0].first + p[i].first + p[i + 1].first) / 3;
            ex_y += (ld)c * (p[0].second + p[i].second + p[i + 1].second) / 3;
        }
        ex_x /= ar, ex_y /= ar;
#include "pattern/cross_2.inc"
        if (abs(s2) != ar2 || (s2 > 0) != (it % 3 != 0))
            fail("polygon area");
        if (fabsl(cx - ex_x) > 1e-7 || fabsl(cy - ex_y) > 1e-7)
            fail("polygon centroid");
        if (it % 3 == 0 || n < 4)
            continue;
        vll ps(2 * n + 1), px(2 * n + 1), py(2 * n + 1);
        auto edge = [&](pll a, pll b) -> array<ll, 3>
        {
            ll c = a.first * b.second - b.first * a.second;
            return {c, c * (a.first + b.first), c * (a.second + b.second)};
        };
        rep(i, 2 * n)
        {
            auto e = edge(p[i % n], p[(i + 1) % n]);
            ps[i + 1] = ps[i] + e[0], px[i + 1] = px[i] + e[1], py[i + 1] = py[i] + e[2];
        }
        rep(q, 10)
        {
            ll u = rnd(0, n - 1), v = rnd(0, n - 1);
            if (u == v || (u + 1) % n == v || (v + 1) % n == u)
                continue;
            ll hi2 = u < v ? v : v + n;
            auto e = edge(p[v], p[u]);
            ll t2 = ps[hi2] - ps[u] + e[0], tx = px[hi2] - px[u] + e[1], ty = py[hi2] - py[u] + e[2];
            vpll sub;
            for (ll i = u;; i = (i + 1) % n)
            {
                sub.pub(p[i]);
                if (i == v)
                    break;
            }
            ll k = sub.size(), b2 = 0, bx = 0, by = 0;
            rep(i, k)
            {
                auto g = edge(sub[i], sub[(i + 1) % k]);
                b2 += g[0], bx += g[1], by += g[2];
            }
            if (t2 != b2 || tx != bx || ty != by || t2 <= 0)
                fail("polygon slice by prefix sums");
            for (auto &pt : p)
            {
                bool in = false;
                for (auto &sp : sub) in |= sp == pt;
                if (in && cr(p[u], p[v], pt) > 0)
                    fail("slice side");
            }
        }
    }
    if (done < 1000)
        fail("polygon too few cases");
}

void t_rangecnt()
{
    rep(it, 5000)
    {
        ll n = rnd(0, 9);
        vll a(n), s(n + 1);
        rep(i, n) a[i] = rnd(-6, 6), s[i + 1] = s[i] + a[i];
        ll lo = rnd(-12, 12), hi = lo + rnd(0, 10);
        ll ex = 0;
        rep(l, n) rep(r, l + 1, n + 1) if (s[r] - s[l] >= lo && s[r] - s[l] <= hi) ex++;
#include "pattern/cumsum_2.inc"
        if (ans != ex)
            fail("range sum count");
    }
}

void t_center()
{
    ll naive_bad = 0;
    rep(it, 5000)
    {
        ll n = rnd(2, 10);
        vll lab(n);
        iota(all(lab), 0);
        shuffle(all(lab), rng);
        vvll g(n);
        rep(v, 1, n)
        {
            ll u = rnd(max<ll>(0, v - 3), v - 1);
            g[lab[u]].pub(lab[v]), g[lab[v]].pub(lab[u]);
        }
        vvll ds(n, vll(n, -1));
        rep(s, n)
        {
            queue<ll> que;
            que.push(s);
            ds[s][s] = 0;
            while (!que.empty())
            {
                ll v = que.front();
                que.pop();
                for (ll u : g[v])
                    if (ds[s][u] == -1)
                        ds[s][u] = ds[s][v] + 1, que.push(u);
            }
        }
#include "src/graph/diameter_1.inc"
        bool nb = false;
        rep(u, n) rep(v, u + 1, n)
        {
            bool ex = ds[u][v] == len;
            bool got = grp[u] != -1 && grp[v] != -1 && grp[u] != grp[v];
            if (ex != got)
                fail("diameter center groups");
            ll x = path[0], y = path.back();
            bool eu = ds[x][u] == len || ds[y][u] == len, ev = ds[x][v] == len || ds[y][v] == len;
            if ((eu && ev) != ex)
                nb = true;
        }
        naive_bad += nb;
    }
    if (naive_bad == 0)
        fail("naive endpoints should break");
}

int main()
{
    t_lists();
    t_multi();
    t_valley();
    t_ndsum();
    t_polygon();
    t_rangecnt();
    t_center();
    cout << "ok forms6" << lf;
    return 0;
}
