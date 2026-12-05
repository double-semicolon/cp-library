#include "base.h"
#include <atcoder/mincostflow>
mt19937_64 rng(31);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
void t_mcf()
{
    const ll BIG = 1000;
    rep(it, 300)
    {
        ll n = rnd(1, 4), m = rnd(1, 4);
        vvll w(n, vll(m));
        rep(i, n) rep(j, m) w[i][j] = rnd(0, 20);
        auto build = [&]()
        {
            atcoder::mcf_graph<ll, ll> g(n + m + 2);
            ll s = n + m, t = n + m + 1;
            rep(i, n) g.add_edge(s, i, 1, 0);
            rep(j, m) g.add_edge(n + j, t, 1, 0);
            rep(i, n) rep(j, m) g.add_edge(i, n + j, 1, BIG - w[i][j]);
            return g;
        };
        vll best(min(n, m) + 1, -1);
        auto dfs = [&](auto &&self, ll i, ll used, ll k, ll sm) -> void
        {
            if (i == n)
            {
                best[k] = max(best[k], sm);
                return;
            }
            self(self, i + 1, used, k, sm);
            rep(j, m) if (!(used >> j & 1)) self(self, i + 1, used | 1LL << j, k + 1, sm + w[i][j]);
        };
        dfs(dfs, 0, 0, 0, 0);
        {
            auto g = build();
            auto [f, c] = g.flow(n + m, n + m + 1);
            if (f != min(n, m) || f * BIG - c != best[f])
                fail("mcf fixed flow");
        }
        {
            auto g = build();
            auto sl = g.slope(n + m, n + m + 1);
            ll ans = 0;
            for (auto [f, c] : sl) ans = max(ans, f * BIG - c);
            if (ans != *max_element(best.begin(), best.end()))
                fail("mcf slope");
            for (auto [f, c] : sl)
                if (f * BIG - c != best[f])
                    fail("mcf slope point");
        }
    }
}
void t_diag()
{
    ll R = 6, n = 2 * R + 1;
    vvll d(n, vll(n, -1));
    queue<pll> q;
    d[R][R] = 0;
    q.push({R, R});
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        for (ll dx : {-1, 1})
            for (ll dy : {-1, 1})
            {
                ll a = x + dx, b = y + dy;
                if (a < 0 || b < 0 || a >= n || b >= n || d[a][b] != -1)
                    continue;
                d[a][b] = d[x][y] + 1;
                q.push({a, b});
            }
    }
    rep(x, n) rep(y, n)
    {
        ll dx = abs(x - R), dy = abs(y - R);
        ll u = abs((x + y) - 2 * R), v = abs((x - y));
        if ((dx + dy) % 2)
        {
            if (d[x][y] != -1)
                fail("diag parity");
            continue;
        }
        if (d[x][y] != max(dx, dy) || d[x][y] != (u + v) / 2)
            fail("diag dist");
    }
    rep(it, 2000)
    {
        ll x1 = rnd(-9, 9), y1 = rnd(-9, 9), x2 = rnd(-9, 9), y2 = rnd(-9, 9);
        ll m = abs(x1 - x2) + abs(y1 - y2);
        ll c = max(abs((x1 + y1) - (x2 + y2)), abs((x1 - y1) - (x2 - y2)));
        if (m != c)
            fail("manhattan");
    }
}
void t_setadd()
{
    rep(it, 2000)
    {
        ll n = rnd(1, 6), q = rnd(1, 12);
        vll a(n, 0), b(n, 0), in(n, 0);
        ll T = 0, sz = 0;
        rep(k, q)
        {
            ll x = rnd(0, n - 1);
            if (in[x])
                in[x] = 0, sz--, a[x] += T;
            else
                in[x] = 1, sz++, a[x] -= T;
            T += sz;
            rep(j, n) if (in[j]) b[j] += sz;
        }
        rep(j, n) if (in[j]) a[j] += T;
        if (a != b)
            fail("set add");
    }
}
void t_rotate()
{
    rep(it, 2000)
    {
        ll x0 = rnd(-9, 9), y0 = rnd(-9, 9), x = x0, y = y0;
        ll sw = 0, sx = 1, sy = 1, cx = 0, cy = 0;
        rep(k, 12)
        {
            ll op = rnd(1, 4), p = rnd(-9, 9);
            if (op == 1)
            {
                ll nx = y, ny = -x;
                x = nx, y = ny;
                sw ^= 1;
                swap(sx, sy), swap(cx, cy);
                sy = -sy, cy = -cy;
            }
            else if (op == 2)
            {
                ll nx = -y, ny = x;
                x = nx, y = ny;
                sw ^= 1;
                swap(sx, sy), swap(cx, cy);
                sx = -sx, cx = -cx;
            }
            else if (op == 3)
            {
                x = 2 * p - x;
                sx = -sx, cx = 2 * p - cx;
            }
            else
            {
                y = 2 * p - y;
                sy = -sy, cy = 2 * p - cy;
            }
            ll gx = sx * (sw ? y0 : x0) + cx, gy = sy * (sw ? x0 : y0) + cy;
            if (gx != x || gy != y)
                fail("rotate flip");
        }
    }
}
void t_bits()
{
    rep(it, 2000)
    {
        ll B = 10, full = (1LL << B) - 1, z = 0, o = full;
        ll x = rnd(0, full), y = x;
        rep(k, 8)
        {
            ll op = rnd(1, 3), a = rnd(0, full);
            if (op == 1)
                z &= a, o &= a, y &= a;
            else if (op == 2)
                z |= a, o |= a, y |= a;
            else
                z ^= a, o ^= a, y ^= a;
            ll g = (x & o) | (~x & z & full);
            if (g != y)
                fail("bit ops");
        }
    }
}
void t_pigeon()
{
    rep(it, 300)
    {
        vll a(8);
        rep(i, 8) a[i] = rnd(1, 1000000000);
        set<ll> st;
        bool dup = false;
        rep(s, 1, 256)
        {
            ll sm = 0;
            rep(i, 8) if (s >> i & 1) sm += a[i];
            if (!st.insert(sm % 200).second)
                dup = true;
        }
        if (!dup)
            fail("pigeon");
    }
}
void t_prefix_graph()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 5), q = rnd(0, 5);
        vpll es;
        rep(i, q)
        {
            ll l = rnd(1, n), r = rnd(l, n);
            es.pub({l - 1, r});
        }
        vll id(n + 1);
        rep(i, n + 1) id[i] = i;
        auto find = [&](auto &&self, ll v) -> ll { return id[v] == v ? v : id[v] = self(self, id[v]); };
        for (auto [a, b] : es) id[find(find, a)] = find(find, b);
        bool con = find(find, 0) == find(find, n);
        bool det = true;
        vll p(n + 1, 0);
        rep(mk, 1, 1LL << n)
        {
            rep(i, n) p[i + 1] = p[i] + (mk >> i & 1);
            bool zero = true;
            for (auto [a, b] : es)
                if (p[b] - p[a] != 0)
                    zero = false;
            if (zero && p[n] != 0)
                det = false;
        }
        if (con && !det)
            fail("prefix graph");
    }
}
int main()
{
    t_mcf();
    t_diag();
    t_setadd();
    t_rotate();
    t_bits();
    t_pigeon();
    t_prefix_graph();
    cout << "ok guide claims" << lf;
    return 0;
}
