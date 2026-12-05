#include "base.h"
mt19937_64 rng(31);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
#define CHK(c) if (!(c)) { cout << "NG " << #c << endl; return 1; }
int main()
{
    rep(it, 20000)
    {
        ll n = rnd(0, 8);
        vll v(n);
        rep(i, n) v[i] = rnd(0, 9);
        multiset<ll> ms(all(v));
        set<ll> st(all(v));
        vll sv = v;
        sort(all(sv));
        ll x = rnd(-1, 10);
        {
            auto it = st.lower_bound(x);
            ll b = INF;
            for (ll y : sv) if (y >= x) b = min(b, y);
            CHK((it == st.end()) == (b == INF));
            if (it != st.end()) CHK(*it == b);
        }
        {
            auto it = st.upper_bound(x);
            ll b = INF;
            for (ll y : sv) if (y > x) b = min(b, y);
            CHK((it == st.end()) == (b == INF));
            if (it != st.end()) CHK(*it == b);
        }
        {
            auto it = st.upper_bound(x);
            ll b = -INF;
            for (ll y : sv) if (y <= x) b = max(b, y);
            CHK((it == st.begin()) == (b == -INF));
            if (it != st.begin()) CHK(*prev(it) == b);
        }
        {
            auto it = st.lower_bound(x);
            ll b = -INF;
            for (ll y : sv) if (y < x) b = max(b, y);
            CHK((it == st.begin()) == (b == -INF));
            if (it != st.begin()) CHK(*prev(it) == b);
        }
        if (n > 0)
        {
            CHK(*st.begin() == sv[0] && *st.rbegin() == sv[n - 1]);
            ll y = v[rnd(0, n - 1)];
            ll c = ms.count(y);
            ms.erase(ms.find(y));
            CHK((ll)ms.count(y) == c - 1 && (ll)ms.size() == n - 1);
            ms.erase(y);
            CHK(ms.count(y) == 0);
            CHK(st.contains(y));
        }
        {
            ll lo = rnd(-1, 10), hi = rnd(lo, 10);
            ll c1 = 0, c2 = 0, c3 = 0;
            for (ll y : sv)
            {
                if (y < x) c1++;
                if (y <= x) c2++;
                if (lo <= y && y <= hi) c3++;
            }
            CHK(lower_bound(all(sv), x) - sv.begin() == c1);
            CHK(upper_bound(all(sv), x) - sv.begin() == c2);
            CHK(upper_bound(all(sv), hi) - lower_bound(all(sv), lo) == c3);
        }
        {
            vll a = v;
            vll id(n); iota(all(id), 0); sort(all(id), [&](ll i, ll j) { return a[i] < a[j]; });
            rep(i, n - 1) CHK(a[id[i]] <= a[id[i + 1]]);
            vll u = v;
            sort(all(u)); u.erase(unique(all(u)), u.end());
            CHK(u == vll(all(st)));
            vll d = v;
            sort(rall(d));
            rep(i, n - 1) CHK(d[i] >= d[i + 1]);
            vpll pv(n);
            rep(i, n) pv[i] = {rnd(0, 5), v[i]};
            sort(all(pv), [&](const pll &x, const pll &y) { return x.second < y.second; });
            rep(i, n - 1) CHK(pv[i].second <= pv[i + 1].second);
        }
        {
            priority_queue<ll, vll, greater<ll>> pq;
            priority_queue<ll> pq2;
            priority_queue<pll, vpll, greater<pll>> pq3;
            for (ll y : v) pq.push(y), pq2.push(y), pq3.push({y, -y});
            rep(i, n)
            {
                CHK(pq.top() == sv[i] && pq2.top() == sv[n - 1 - i] && pq3.top().first == sv[i]);
                pq.pop(); pq2.pop(); pq3.pop();
            }
        }
        {
            map<ll, ll> m;
            for (ll y : v) m[y] += 1;
            ll before = m.size();
            CHK(m.contains(x) == (st.count(x) > 0));
            CHK((ll)m.size() == before);
            for (auto &[k, val] : m) val *= 2;
            for (auto [k, val] : m) CHK(val == 2 * (ll)count(all(v), k));
            auto itm = m.lower_bound(x);
            auto its = st.lower_bound(x);
            CHK((itm == m.end()) == (its == st.end()));
            if (itm != m.end()) CHK(itm->first == *its);
        }
    }
    rep(it, 300000)
    {
        ll x = it < 100000 ? it : it < 200000 ? rnd(0, (ll)1e18) : 0;
        if (it >= 200000)
        {
            ll b = rnd(0, 1000000000);
            x = b * b + rnd(-1, 1);
            if (x < 0) x = 0;
        }
        ll r = sqrtl(x); while (r * r > x) r--; while ((r + 1) * (r + 1) <= x) r++;
        CHK(r * r <= x && (r + 1) * (r + 1) > x);
        ll a = rnd(1, (ll)2e9), b = rnd(1, (ll)2e9), lim = rnd(1, (ll)4e18);
        CHK((a > lim / b) == ((__int128)a * b > lim));
        ll m = rnd(1, (ll)1e18), p = rnd(0, (ll)1e18), q = rnd(0, (ll)1e18);
        ll got = (ll)((__int128)p * q % m);
        CHK(got >= 0 && got < m);
    }
    CHK(stoll("123456789012345678") == 123456789012345678LL && to_string(-45) == "-45");
    CHK('7' - '0' == 7 && (char)('0' + 3) == '3' && 'c' - 'a' == 2 && (char)('a' + 25) == 'z');
    CHK(isupper('A') && islower('b') && (char)toupper('q') == 'Q' && (char)tolower('Q') == 'q');
    {
        deque<ll> dq;
        dq.push_front(2); dq.push_back(3); dq.push_front(1);
        CHK(dq[0] == 1 && dq[2] == 3);
        dq.pop_front(); dq.pop_back();
        CHK(dq.size() == 1 && dq[0] == 2);
        ostringstream os;
        vll a = {1, 2, 3};
        ll n = 3;
        rep(i, n) os << a[i] << " \n"[i == n - 1];
        os << fixed << setprecision(15) << 0.5L << lf;
        CHK(os.str() == "1 2 3\n0.500000000000000\n");
        vll v = {3, 1, 2};
        reverse(all(v));
        CHK(v == vll({2, 1, 3}));
    }
    cout << "ok stl sheet" << lf;
    return 0;
}
