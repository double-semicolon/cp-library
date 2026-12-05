#include "base.h"
#include "graph/topo.h"
mt19937_64 rng(83);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
int main()
{
    rep(it, 20000)
    {
        ll n = rnd(1, 6), m = rnd(0, 9);
        vll pm(n);
        iota(all(pm), 0);
        shuffle(all(pm), rng);
        vvll g(n);
        set<pll> es;
        rep(i, m)
        {
            ll a = rnd(0, n - 1), b = rnd(0, n - 1);
            if (a >= b) continue;
            g[pm[a]].pub(pm[b]);
            es.insert({pm[a], pm[b]});
        }
        vll ord = topo_sort(g);
        bool uq = (ll)ord.size() == n;
        rep(i, n - 1) if (uq && !es.count({ord[i], ord[i + 1]})) uq = false;
        vll p(n);
        iota(all(p), 0);
        ll cnt = 0;
        do
        {
            vll pos(n);
            rep(i, n) pos[p[i]] = i;
            bool ok = true;
            for (auto [a, b] : es) if (pos[a] > pos[b]) ok = false;
            cnt += ok;
        } while (nexper(p));
        if (uq != (cnt == 1))
        {
            cout << "NG unique" << endl;
            return 1;
        }
    }
    rep(it, 20000)
    {
        ll n = rnd(1, 6), m = rnd(0, 12), s = rnd(0, n - 1);
        vvll g(n);
        vpll es;
        rep(i, m)
        {
            ll a = rnd(0, n - 1), b = rnd(0, n - 1);
            if (a == b) continue;
            g[a].pub(b);
            es.pub({a, b});
        }
        vll d(n, -1);
        queue<ll> q;
        d[s] = 0;
        q.push(s);
        while (!q.empty())
        {
            ll u = q.front();
            q.pop();
            for (ll v : g[u]) if (d[v] == -1) d[v] = d[u] + 1, q.push(v);
        }
        ll ans = INF;
        for (auto [a, b] : es) if (b == s && d[a] != -1) ans = min(ans, d[a] + 1);
        ll br = INF;
        vll path = {s};
        vector<char> used(n, 0);
        auto dfs = [&](auto &&self, ll u) -> void
        {
            for (ll v : g[u])
            {
                if (v == s) br = min(br, (ll)path.size());
                else if (!used[v])
                {
                    used[v] = 1;
                    path.pub(v);
                    self(self, v);
                    path.pob();
                    used[v] = 0;
                }
            }
        };
        used[s] = 1;
        dfs(dfs, s);
        if (ans != br)
        {
            cout << "NG cycle" << endl;
            return 1;
        }
    }
    cout << "ok topo unique, shortest cycle through s" << lf;
    return 0;
}
