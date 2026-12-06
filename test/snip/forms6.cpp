#include "base.h"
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

int main()
{
    t_lists();
    t_multi();
    cout << "ok forms6" << lf;
    return 0;
}
