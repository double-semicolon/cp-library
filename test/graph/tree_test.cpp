#include "graph/topo.h"
#include "graph/tree.h"
#include "graph/diameter.h"
#include "graph/doubling.h"
#include "graph/bipartite.h"

mt19937_64 rng(13);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

void test_topo()
{
    ll cyc = 0;
    rep(it, 3000)
    {
        ll n = rnd(1, 6), m = rnd(0, 8);
        vvll g(n);
        rep(i, m)
        {
            ll a = rnd(0, n - 1), b = rnd(0, n - 1);
            if (it % 2 && a >= b)
                continue;
            g[a].push_back(b);
        }
        vll p(n), best;
        iota(p.begin(), p.end(), 0);
        do
        {
            vll pos(n);
            rep(i, n) pos[p[i]] = i;
            bool ok = true;
            rep(u, n) for (ll v : g[u]) if (pos[u] >= pos[v]) ok = false;
            if (ok)
            {
                best = p;
                break;
            }
        } while (next_permutation(p.begin(), p.end()));
        vll r = topo_sort(g);
        if (best.empty())
        {
            cyc++;
            if ((ll)r.size() >= n)
                fail("topo cycle");
        }
        else if (r != best)
            fail("topo");
    }
    if (cyc < 300)
        fail("topo few cycles");
}

void test_tree()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 10), root = rnd(0, n - 1);
        vll lab(n);
        iota(lab.begin(), lab.end(), 0);
        shuffle(lab.begin(), lab.end(), rng);
        vvpll g(n);
        vvll gu(n);
        rep(i, 1, n)
        {
            ll a = lab[i], b = lab[rnd(0, i - 1)], w = rnd(1, 9);
            g[a].push_back({b, w});
            g[b].push_back({a, w});
            gu[a].push_back(b);
            gu[b].push_back(a);
        }
        vll bp(n, -1), bd(n, 0), bw(n, 0);
        auto dfs = [&](auto &&f, ll u) -> void
        {
            for (auto [v, w] : g[u])
            {
                if (v == bp[u])
                    continue;
                bp[v] = u;
                bd[v] = bd[u] + 1;
                bw[v] = bw[u] + w;
                f(f, v);
            }
        };
        dfs(dfs, root);
        auto isanc = [&](ll r, ll v)
        {
            for (; v != -1; v = bp[v])
                if (v == r)
                    return true;
            return false;
        };
        Tree t(g, root), tu(gu, root);
        if (t.par != bp || t.dep != bd || t.wdep != bw || tu.wdep != bd)
            fail("tree par dep");
        if ((ll)t.ord.size() != n || t.ord[0] != root)
            fail("tree ord");
        rep(v, n)
        {
            if (t.ord[t.in[v]] != v)
                fail("tree in");
            if (v != root && t.in[bp[v]] >= t.in[v])
                fail("tree order");
            set<ll> a, b;
            rep(i, t.in[v], t.out[v]) a.insert(t.ord[i]);
            rep(x, n) if (isanc(v, x)) b.insert(x);
            if (a != b || t.sz[v] != (ll)b.size())
                fail("tree sub");
        }
        rep(u, n) rep(v, n)
        {
            ll x = u;
            while (!isanc(x, v))
                x = bp[x];
            if (t.lca(u, v) != x)
                fail("tree lca");
            if (t.dist(u, v) != bw[u] + bw[v] - 2 * bw[x])
                fail("tree dist");
            if (tu.dist(u, v) != bd[u] + bd[v] - 2 * bd[x])
                fail("tree dist unweighted");
            if (t.in_sub(u, v) != isanc(u, v))
                fail("tree in_sub");
        }
        rep(v, n) rep(k, n + 2)
        {
            ll x = v;
            rep(i, k) if (x != -1) x = bp[x];
            if (t.up(v, k) != x)
                fail("tree up");
        }
        auto [len, path] = diameter(g);
        ll best = 0;
        rep(u, n) rep(v, n) best = max(best, t.dist(u, v));
        if (len != best || path.empty())
            fail("diameter len");
        ll s = 0;
        rep(i, (ll)path.size() - 1)
        {
            ll w = -1;
            for (auto [v, c] : g[path[i]])
                if (v == path[i + 1])
                    w = c;
            if (w == -1)
                fail("diameter path");
            s += w;
        }
        if (s != len || t.dist(path[0], path.back()) != len)
            fail("diameter path len");
        auto [len2, path2] = diameter(gu);
        ll best2 = 0;
        rep(u, n) rep(v, n) best2 = max(best2, tu.dist(u, v));
        if (len2 != best2 || (ll)path2.size() != len2 + 1)
            fail("diameter unweighted");
    }
}

void test_tree_part()
{
    rep(it, 2000)
    {
        ll n = rnd(1, 8), ex = rnd(1, 4), tot = n + ex;
        vll lab(tot);
        iota(lab.begin(), lab.end(), 0);
        shuffle(lab.begin(), lab.end(), rng);
        vvll g(tot), h(n);
        rep(i, 1, n)
        {
            ll j = rnd(0, i - 1);
            g[lab[i]].push_back(lab[j]);
            g[lab[j]].push_back(lab[i]);
            h[i].push_back(j);
            h[j].push_back(i);
        }
        rep(i, n + 1, tot)
        {
            if (rnd(0, 1))
                continue;
            ll j = rnd(n, i - 1);
            g[lab[i]].push_back(lab[j]);
            g[lab[j]].push_back(lab[i]);
        }
        Tree t(g, lab[0]), s(h, 0);
        if ((ll)t.ord.size() != n)
            fail("part ord");
        rep(i, n)
        {
            ll v = lab[i];
            if (t.dep[v] != s.dep[i] || t.sz[v] != s.sz[i] || t.out[v] - t.in[v] != s.sz[i] || t.ord[t.in[v]] != v)
                fail("part in tree");
            if ((t.par[v] == -1) != (s.par[i] == -1) || (t.par[v] != -1 && t.par[v] != lab[s.par[i]]))
                fail("part par");
            rep(j, n)
            {
                if (t.lca(v, lab[j]) != lab[s.lca(i, j)] || t.dist(v, lab[j]) != s.dist(i, j) || t.in_sub(v, lab[j]) != s.in_sub(i, j))
                    fail("part lca");
            }
        }
        rep(i, n, tot)
        {
            ll v = lab[i];
            if (t.dep[v] != -1 || t.sz[v] != 0 || t.in[v] != -1 || t.out[v] != -1 || t.par[v] != -1)
                fail("part outside");
            rep(j, tot) if (t.in_sub(lab[j], v) || t.in_sub(v, lab[j])) fail("part in_sub outside");
            rep(k, 3) if (t.up(v, k) != -1) fail("part up outside");
        }
    }
}

void test_doubling()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 8);
        vll to(n);
        rep(i, n) to[i] = rnd(it % 2 ? 0 : -1, n - 1);
        Doubling a(to), b(to, 40);
        rep(v, n)
        {
            ll x = v;
            rep(k, 41)
            {
                if (a.jump(v, k) != x || b.jump(v, k) != x)
                    fail("doubling");
                if (x != -1)
                    x = to[x];
            }
            ll p = rnd(0, 500000000000000000LL), q = rnd(0, 500000000000000000LL);
            ll y = a.jump(v, p);
            if (a.jump(v, p + q) != (y == -1 ? -1 : a.jump(y, q)))
                fail("doubling big");
        }
    }
}

void test_bipartite()
{
    ll ng = 0;
    rep(it, 3000)
    {
        ll n = rnd(1, 7), m = rnd(0, 8);
        vvll g(n);
        rep(i, m)
        {
            ll a = rnd(0, n - 1), b = rnd(0, n - 1);
            g[a].push_back(b);
            g[b].push_back(a);
        }
        bool any = false;
        rep(bit, 1LL << n)
        {
            bool ok = true;
            rep(u, n) for (ll v : g[u]) if ((bit >> u & 1) == (bit >> v & 1)) ok = false;
            if (ok)
                any = true;
        }
        vll c = bipartite(g);
        if (c.empty() == any)
            fail("bipartite");
        if (!any)
            ng++;
        if (any)
            rep(u, n)
            {
                if (c[u] != 0 && c[u] != 1)
                    fail("bipartite color");
                for (ll v : g[u])
                    if (c[u] == c[v])
                        fail("bipartite edge");
            }
    }
    if (ng < 300)
        fail("bipartite few");
}

void test_tree_jump()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 10);
        vvll g(n);
        rep(v, 1, n)
        {
            ll p = rnd(0, v - 1);
            g[p].push_back(v);
            g[v].push_back(p);
        }
        ll root = rnd(0, n - 1);
        Tree t(g, root);
        rep(u, n) rep(v, n)
        {
            vll pu, pv;
            for (ll x = u; x != -1; x = t.par[x]) pu.push_back(x);
            for (ll x = v; x != -1; x = t.par[x]) pv.push_back(x);
            while (pu.size() >= 2 && pv.size() >= 2 && pu[pu.size() - 2] == pv[pv.size() - 2])
            {
                pu.pop_back();
                pv.pop_back();
            }
            pv.pop_back();
            vll path = pu;
            for (ll i = (ll)pv.size() - 1; i >= 0; i--) path.push_back(pv[i]);
            rep(k, -1, (ll)path.size() + 2)
            {
                ll ex = 0 <= k && k < (ll)path.size() ? path[k] : -1;
                if (t.jump(u, v, k) != ex)
                {
                    cout << "NG tree jump" << endl;
                    exit(1);
                }
            }
        }
    }
}

int main()
{
    test_topo();
    test_tree();
    test_tree_jump();
    test_tree_part();
    test_doubling();
    test_bipartite();
    cout << "ok topo tree diameter doubling bipartite" << lf;
    return 0;
}
