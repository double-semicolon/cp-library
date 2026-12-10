#include "base.h"
mt19937_64 rng(31);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cerr << "NG " << s << endl;
    exit(1);
}
int main()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 7), c = rnd(0, 2);
        vector<string> v(n);
        rep(i, n)
        {
            ll m = rnd(1, 5);
            v[i] = string(m, 'a');
            rep(j, m) v[i][j] = 'a' + rnd(0, c);
        }
        vll id(n);
        iota(all(id), 0LL);
        string e, e2;
        bool st0 = true;
        do
        {
            string u;
            rep(i, n) u += v[id[i]];
            if (st0 || u < e) e = u;
            if (st0 || u > e2) e2 = u;
            st0 = false;
        } while (next_permutation(all(id)));
        vector<string> w = v;
        sort(all(w), [&](const string &x, const string &y) { return x + y > y + x; });
        string g2;
        for (auto &x : w) g2 += x;
        if (g2 != e2) fail("concat max");
        sort(all(v), [&](const string &x, const string &y) { return x.size() < y.size(); });
        auto f = [&](const string &x, const string &y) { return x + y < y + x; };
        multiset<string, decltype(f)> st(f);
        for (auto &x : v) st.insert(x);
        string g;
        for (auto &x : st) g += x;
        if (g != e) fail("multiset concat min");
    }
    rep(it, 20)
    {
        ll n = rnd(1000, 3000);
        vector<string> v(n);
        rep(i, n)
        {
            ll m = rnd(0, 20) == 0 ? rnd(1, 300) : rnd(1, 4);
            v[i] = string(m, 'a');
            if (rnd(0, 1)) rep(j, m) v[i][j] = 'a' + rnd(0, 1);
        }
        vector<string> w = v;
        sort(all(w), [&](const string &x, const string &y) { return x + y < y + x; });
        sort(all(v), [&](const string &x, const string &y) { return x.size() < y.size(); });
        ll cur = 0, cnt = 0;
        bool bad = false;
        auto f = [&](const string &x, const string &y)
        {
            cnt++;
            if ((ll)max(x.size(), y.size()) > cur) bad = true;
            return x + y < y + x;
        };
        multiset<string, decltype(f)> st(f);
        ll lim = 2;
        while ((1LL << (lim / 2 - 1)) < n + 1) lim += 2;
        for (auto &x : v)
        {
            cur = x.size();
            cnt = 0;
            st.insert(x);
            if (cnt > lim) fail("multiset compare count");
        }
        if (bad) fail("multiset longer partner");
        string a, b;
        for (auto &x : st) a += x;
        for (auto &x : w) b += x;
        if (a != b) fail("multiset vs sort");
    }
    rep(it, 300)
    {
        ll h = rnd(1, 6), w = rnd(1, 6);
        vector<string> g(h, string(w, '.'));
        rep(i, h) rep(j, w) if (rnd(0, 1)) g[i][j] = '#';
        ll e = 0;
        rep(u, h) rep(d, u, h) rep(l, w) rep(r, l, w)
        {
            ll t = 0;
            rep(i, u, d + 1) rep(j, l, r + 1) t += g[i][j] == '#' ? 1 : -1;
            if (t == 0) e++;
        }
        ll b = h * w, ans = 0;
        vll cnt(2 * b + 1, 0);
        rep(u, h)
        {
            vll c(w, 0);
            rep(d, u, h)
            {
                rep(j, w) c[j] += g[d][j] == '#' ? 1 : -1;
                ll p = b;
                cnt[p]++;
                rep(j, w)
                {
                    p += c[j];
                    ans += cnt[p];
                    cnt[p]++;
                }
                p = b;
                cnt[p]--;
                rep(j, w)
                {
                    p += c[j];
                    cnt[p]--;
                }
            }
        }
        for (ll x : cnt)
            if (x != 0) fail("undo");
        if (ans != e) fail("balanced rectangles");
    }
    ll bad = 0;
    rep(it, 3000)
    {
        ll n = rnd(2, 5), K = rnd(1, n);
        vector<string> v(n);
        rep(i, n)
        {
            ll m = rnd(1, 3);
            v[i] = string(m, 'a');
            rep(j, m) v[i][j] = 'a' + rnd(0, 1);
        }
        vll id(n);
        iota(all(id), 0LL);
        string e;
        bool st0 = true;
        do
        {
            string u;
            rep(i, K) u += v[id[i]];
            if (st0 || u < e) e = u;
            st0 = false;
        } while (next_permutation(all(id)));
        sort(all(v), [&](const string &x, const string &y) { return x + y < y + x; });
        vector<vector<string>> dp(n + 1, vector<string>(K + 1, "~")), fr = dp;
        dp[n][0] = "";
        for (ll i = n - 1; i >= 0; i--)
            rep(j, K + 1)
            {
                dp[i][j] = dp[i + 1][j];
                if (j >= 1 && dp[i + 1][j - 1] != "~") chmin(dp[i][j], v[i] + dp[i + 1][j - 1]);
            }
        if (dp[0][K] != e) fail("choose K from back");
        fr[0][0] = "";
        rep(i, n) rep(j, K + 1)
        {
            fr[i + 1][j] = fr[i][j];
            if (j >= 1 && fr[i][j - 1] != "~") chmin(fr[i + 1][j], fr[i][j - 1] + v[i]);
        }
        if (fr[n][K] != e) bad++;
    }
    if (bad == 0) fail("front dp never wrong");
    cout << "ok claim fix misc" << lf;
    return 0;
}
