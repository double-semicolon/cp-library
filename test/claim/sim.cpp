#include "graph/dijkstra.h"
#include "graph/uf.h"
mt19937_64 rng(67);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

void t_rect()
{
    rep(it, 3000)
    {
        ll h = rnd(1, 6), w = rnd(1, 6), q = rnd(0, 8);
        vll r(q), c(q), x(q);
        vvll ex(h, vll(w, 0));
        rep(k, q)
        {
            r[k] = rnd(1, h), c[k] = rnd(1, w), x[k] = rnd(1, 9);
            rep(i, r[k]) rep(j, c[k]) ex[i][j] = x[k];
        }
        vvll g(h, vll(w, 0));
        vll dn(h, 0);
        ll steps = 0;
        for (ll k = q - 1; k >= 0; k--)
            for (ll i = r[k] - 1; i >= 0 && dn[i] < c[k]; i--)
            {
                rep(j, dn[i], c[k]) g[i][j] = x[k], steps++;
                dn[i] = c[k];
            }
        if (g != ex || steps > h * w)
            fail("rect overwrite from corner");
        rep(i, h - 1) if (dn[i] < dn[i + 1]) fail("rect dn order");
    }
}

void t_paint()
{
    ll bad = 0;
    rep(it, 3000)
    {
        ll n = rnd(1, 6), q = rnd(0, 14);
        vll in(n, 1), ex(n, 0), col(n, 0), t(n, 0), col2(n, 0);
        ll g = 0, cnt = 0;
        rep(k, q)
        {
            if (rnd(0, 1))
            {
                ll x = rnd(0, n - 1);
                if (in[x])
                {
                    if (cnt > t[x])
                        col[x] = g;
                    col2[x] = g;
                }
                else
                    t[x] = cnt;
                in[x] ^= 1;
            }
            else
            {
                g = rnd(1, 5);
                cnt++;
                rep(i, n) if (in[i]) ex[i] = g;
            }
        }
        rep(i, n) if (in[i])
        {
            if (cnt > t[i])
                col[i] = g;
            col2[i] = g;
        }
        if (col != ex)
            fail("paint members with count");
        if (col2 != ex)
            bad++;
    }
    if (bad == 0)
        fail("paint without count should break");
}

void t_expand()
{
    rep(it, 2000)
    {
        ll n = rnd(1, 9);
        vll a(n + 1);
        rep(i, 1, n + 1) a[i] = rnd(-9, 9);
        vll s0(n + 1), s1(n + 1), s2(n + 1), s(n + 1), ss(n + 2);
        rep(i, 1, n + 1)
        {
            s0[i] = s0[i - 1] + a[i];
            s1[i] = s1[i - 1] + i * a[i];
            s2[i] = s2[i - 1] + i * i * a[i];
            s[i] = s[i - 1] + a[i];
        }
        rep(i, n + 1) ss[i + 1] = ss[i] + s[i];
        rep(L, 1, n + 1) rep(R, L, n + 1)
        {
            ll ex = 0;
            rep(l, L, R + 1) rep(r, l, R + 1) rep(j, l, r + 1) ex += a[j];
            ll S0 = s0[R] - s0[L - 1], S1 = s1[R] - s1[L - 1], S2 = s2[R] - s2[L - 1];
            if (-S2 + (L + R) * S1 - (L - 1) * (R + 1) * S0 != ex)
                fail("expand into three cumsums");
            rep(j, L, R + 1)
            {
                ll c = 0;
                rep(l, L, R + 1) rep(r, l, R + 1) if (l <= j && j <= r) c++;
                if (c != (j - L + 1) * (R - j + 1))
                    fail("count of intervals inside");
            }
        }
        rep(d, 1, n + 1)
        {
            ll ex = 0;
            rep(l, 0, n - d + 1) ex += s[l + d] - s[l];
            ll got = (ss[n + 1] - ss[d]) - (ss[n - d + 1] - ss[0]);
            if (got != ex)
                fail("sum of intervals of length d");
        }
    }
}

void t_hamming()
{
    rep(it, 1500)
    {
        ll n = rnd(2, 9), m = rnd(2, 6);
        vector<string> s(n, string(m, 'a'));
        rep(i, n) rep(j, m) s[i][j] = 'a' + rnd(0, 2);
        vll ex(m + 1);
        rep(i, n) rep(j, i + 1, n)
        {
            ll d = 0;
            rep(k, m) d += s[i][k] != s[j][k];
            ex[d]++;
        }
        vll t(3);
        rep(b, 1LL << m)
        {
            ll pc = __builtin_popcountll(b);
            if (pc > 2)
                continue;
            map<string, ll> cnt;
            rep(i, n)
            {
                string u = s[i];
                rep(k, m) if (b >> k & 1) u[k] = '?';
                t[pc] += cnt[u]++;
            }
        }
        ll d1 = t[1] - m * t[0];
        ll d2 = t[2] - (m - 1) * d1 - m * (m - 1) / 2 * t[0];
        if (t[0] != ex[0] || d1 != ex[1] || d2 != ex[2])
            fail("hamming by masking");
    }
}

void t_gcd_mst()
{
    rep(it, 3000)
    {
        ll n = rnd(2, 7), mx = 30;
        set<ll> st;
        while ((ll)st.size() < n) st.insert(rnd(1, mx));
        vll a(all(st));
        vector<array<ll, 3>> es;
        rep(i, n) rep(j, i + 1, n) es.pub({gcd(a[i], a[j]), i, j});
        sort(rall(es));
        UF u1(n);
        ll ex = 0;
        for (auto [c, x, y] : es)
            if (u1.unite(x, y))
                ex += c;
        vll id(mx + 1, -1);
        rep(i, n) id[a[i]] = i;
        UF u2(n);
        ll got = 0;
        for (ll d = mx; d >= 1; d--)
        {
            ll last = -1;
            for (ll x = d; x <= mx; x += d)
                if (id[x] != -1)
                {
                    if (last != -1 && u2.unite(last, id[x]))
                        got += d;
                    last = id[x];
                }
        }
        if (got != ex)
            fail("gcd spanning tree by chains");
    }
}

void t_tree_count()
{
    rep(n, 1, 7)
    {
        map<vll, ll> tally;
        auto run = [&](const vvll &g)
        {
            set<ll> s = {0};
            vll p, used(n, 0);
            rep(k, n)
            {
                ll x = *s.begin();
                s.erase(s.begin());
                p.pub(x);
                used[x] = 1;
                for (ll v : g[x])
                    if (!used[v])
                        s.insert(v);
            }
            tally[p]++;
        };
        if (n <= 2)
        {
            vvll g(n);
            if (n == 2)
                g[0].pub(1), g[1].pub(0);
            run(g);
        }
        else
        {
            ll tot = 1;
            rep(i, n - 2) tot *= n;
            rep(code, tot)
            {
                vll pr(n - 2), deg(n, 1);
                ll c = code;
                rep(i, n - 2) pr[i] = c % n, c /= n, deg[pr[i]]++;
                vvll g(n);
                rep(i, n - 2)
                {
                    rep(v, n) if (deg[v] == 1)
                    {
                        g[v].pub(pr[i]), g[pr[i]].pub(v);
                        deg[v]--, deg[pr[i]]--;
                        break;
                    }
                }
                ll u = -1;
                rep(v, n) if (deg[v] == 1)
                {
                    if (u == -1)
                        u = v;
                    else
                        g[u].pub(v), g[v].pub(u);
                }
                run(g);
            }
        }
        vll q(n);
        iota(all(q), 0);
        do
        {
            if (q[0] != 0)
                break;
            ll got = 1;
            rep(i, 1, n)
            {
                ll L = -1;
                for (ll j = i - 1; j >= 0; j--)
                    if (q[j] > q[i])
                    {
                        L = j;
                        break;
                    }
                got *= L == -1 ? i : i - L;
            }
            ll ex = tally.count(q) ? tally[q] : 0;
            if (got != ex)
                fail("count trees by parents");
        } while (next_permutation(all(q)));
    }
}

void t_wheel()
{
    rep(it, 2000)
    {
        ll n = rnd(3, 7);
        vll a(n), b(n);
        rep(i, n) a[i] = rnd(1, 9), b[i] = rnd(1, 9);
        const ll INF = 1e18;
        vvll w(n + 1, vll(n + 1, INF));
        vvpll g(n + 1);
        rep(i, n + 1) w[i][i] = 0;
        rep(i, n)
        {
            ll j = (i + 1) % n;
            w[i][j] = min(w[i][j], a[i]), w[j][i] = min(w[j][i], a[i]);
            w[i][n] = w[n][i] = b[i];
            g[i].pub({j, a[i]}), g[j].pub({i, a[i]});
            g[i].pub({n, b[i]}), g[n].pub({i, b[i]});
        }
        rep(k, n + 1) rep(i, n + 1) rep(j, n + 1) w[i][j] = min(w[i][j], w[i][k] + w[k][j]);
        vll d = dijkstra(g, n);
        vll s(n + 1);
        rep(i, n) s[i + 1] = s[i] + a[i];
        rep(x, n) rep(y, x + 1, n)
        {
            ll arc = s[y] - s[x];
            ll got = min({arc, s[n] - arc, d[x] + d[y]});
            if (got != w[x][y])
                fail("wheel distance");
        }
        rep(x, n) if (d[x] != w[x][n]) fail("wheel center");
    }
}

void t_automaton()
{
    rep(it, 3000)
    {
        ll n = rnd(0, 12);
        string s(n, 'A');
        rep(i, n) s[i] = 'A' + rnd(0, 3);
        ll ex = 0;
        rep(i, n - 2) if (s.substr(i, 3) == "ABC") ex++;
        ll st = 0, got = 0;
        for (char ch : s)
        {
            if (ch == 'A')
                st = 1;
            else if (st == 1 && ch == 'B')
                st = 2;
            else if (st == 2 && ch == 'C')
                got++, st = 0;
            else
                st = 0;
        }
        if (got != ex)
            fail("ABC automaton");
    }
    string s = "AAAB";
    ll st = 0, got = 0;
    for (char ch : s)
    {
        if (st == 2 && ch == 'B')
            got++, st = 0;
        else if (st == 1 && ch == 'A')
            st = 2;
        else if (ch == 'A')
            st = 1;
        else
            st = 0;
    }
    if (got != 0)
        fail("AAB naive automaton should miss AAAB");
}

void t_perm_rank()
{
    rep(n, 1, 8)
    {
        set<vll> seen;
        vll r(n, 0);
        while (true)
        {
            vll p;
            rep(k, n)
            {
                for (ll &x : p)
                    if (x >= r[k])
                        x++;
                p.pub(r[k]);
            }
            vll q = p;
            sort(all(q));
            rep(i, n) if (q[i] != i) fail("perm rank not permutation");
            if (!seen.insert(p).second)
                fail("perm rank duplicate");
            ll i = n - 1;
            while (i >= 0 && r[i] == i) r[i--] = 0;
            if (i < 0)
                break;
            r[i]++;
        }
        ll fc = 1;
        rep(i, 1, n + 1) fc *= i;
        if ((ll)seen.size() != fc)
            fail("perm rank count");
    }
}

void t_adjacent()
{
    ll alpha_bad = 0;
    rep(it, 4000)
    {
        ll n = rnd(1, 8);
        string s(n, 'a');
        rep(i, n) s[i] = 'a' + rnd(0, 2);
        sort(all(s));
        bool ex = false;
        string t = s;
        do
        {
            bool ok = true;
            rep(i, n - 1) if (t[i] == t[i + 1]) ok = false;
            if (ok)
                ex = true;
        } while (!ex && next_permutation(all(t)));
        vll cnt(26);
        for (char c : s) cnt[c - 'a']++;
        ll mx = *max_element(all(cnt));
        if (ex != (mx <= (n + 1) / 2))
            fail("adjacent distinct condition");
        rep(ty, 2)
        {
            vll ord(26);
            iota(all(ord), 0);
            if (ty == 0)
                stable_sort(all(ord), [&](ll x, ll y) { return cnt[x] > cnt[y]; });
            string res(n, '?');
            ll pos = 0;
            for (ll c : ord) rep(j, cnt[c])
            {
                res[pos] = 'a' + c;
                pos += 2;
                if (pos >= n)
                    pos = 1;
            }
            bool ok = true;
            rep(i, n - 1) if (res[i] == res[i + 1]) ok = false;
            if (ty == 0 && ok != ex)
                fail("adjacent distinct build");
            if (ty == 1 && ex && !ok)
                alpha_bad++;
        }
    }
    if (alpha_bad == 0)
        fail("alphabet order should break");
}

void t_rowcol()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 5), q = rnd(1, 12);
        vvll g(n, vll(n, 0));
        vll tr(n, 0), tc(n, 0);
        ll ans = 0;
        rep(t, 1, q + 1)
        {
            ll x = rnd(0, n - 1);
            if (rnd(0, 1))
            {
                rep(j, n) if (tc[j] >= tr[x]) ans++;
                tr[x] = t;
                rep(j, n) g[x][j] = 1;
            }
            else
            {
                rep(i, n) if (tr[i] > tc[x]) ans--;
                tc[x] = t;
                rep(i, n) g[i][x] = 0;
            }
            ll ex = 0;
            rep(i, n) rep(j, n)
            {
                ex += g[i][j];
                if (g[i][j] != (tr[i] > tc[j]))
                    fail("row col later one wins");
            }
            if (ans != ex)
                fail("row col count by time");
        }
    }
}

void t_adjsum()
{
    rep(it, 20000)
    {
        ll n = rnd(2, 6), m = rnd(3, 9);
        vll a(n), b(n - 1);
        rep(i, n) a[i] = rnd(0, m - 1);
        rep(i, n - 1) b[i] = rnd(0, m - 1);
        ll best = 1e18, cand = 1e18;
        rep(x, m)
        {
            ll t = x, cost = 0;
            bool zero = false;
            rep(i, n)
            {
                ll c = ((t - a[i]) % m + m) % m;
                cost += c;
                if (c == 0)
                    zero = true;
                if (i + 1 < n)
                    t = ((b[i] - t) % m + m) % m;
            }
            best = min(best, cost);
            if (zero)
                cand = min(cand, cost);
        }
        if (best != cand)
            fail("adjacent sums candidates");
    }
}

int main()
{
    t_rect();
    t_paint();
    t_expand();
    t_hamming();
    t_gcd_mst();
    t_tree_count();
    t_wheel();
    t_automaton();
    t_perm_rank();
    t_adjacent();
    t_rowcol();
    t_adjsum();
    cout << "ok sim" << lf;
    return 0;
}
