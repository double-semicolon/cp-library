#include "base.h"
mt19937_64 rng(77);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
const ll P = 998244353;
int main()
{
    rep(it, 5000)
    {
        ll n = rnd(0, 14);
        string s(n, 'A');
        for (char &c : s) c = 'A' + rnd(0, 2);
        {
#include "pattern/stack_erase_0.inc"
            string b = s;
            while (true)
            {
                auto p = b.find("ABC");
                if (p == string::npos)
                    break;
                b.erase(p, 3);
            }
            if (st != b)
                fail("take abc");
        }
        for (char &c : s) c = "()a"[rnd(0, 2)];
        {
#include "pattern/stack_erase_1.inc"
            vll bm(n, -1);
            string b = s;
            vll alive(n, 1);
            while (true)
            {
                bool f = false;
                rep(i, n) if (alive[i] && b[i] == '(')
                {
                    ll j = i + 1;
                    while (j < n && (!alive[j] || (b[j] != '(' && b[j] != ')'))) j++;
                    if (j < n && b[j] == ')')
                    {
                        bm[i] = j, bm[j] = i;
                        alive[i] = alive[j] = 0;
                        f = true;
                        break;
                    }
                }
                if (!f)
                    break;
            }
            if (mate != bm)
                fail("paren mate");
        }
    }
    rep(it, 5000)
    {
        vll a, cur;
        ll n0 = rnd(0, 5), nxtv = 0;
        rep(i, n0) a.pub(nxtv++);
        shuffle(all(a), rng);
        cur = a;
#include "pattern/linked_list_0.inc"
        ll last = H;
        for (ll x : a)
        {
            ins(last, x);
            last = x;
        }
        rep(q, 20)
        {
            ll t = rnd(0, 2);
            if (t <= 1 || cur.empty())
            {
                ll y = nxtv++;
                if (cur.empty() || rnd(0, 4) == 0)
                {
                    ins(H, y);
                    cur.insert(cur.begin(), y);
                }
                else
                {
                    ll i = rnd(0, (ll)cur.size() - 1);
                    ins(cur[i], y);
                    cur.insert(cur.begin() + i + 1, y);
                }
            }
            else
            {
                ll i = rnd(0, (ll)cur.size() - 1);
                del(cur[i]);
                cur.erase(cur.begin() + i);
            }
            vll got;
            for (ll x = nx[H]; x != T; x = nx[x]) got.pub(x);
            if (got != cur)
                fail("linked list");
        }
    }
    rep(it, 3000)
    {
        ll n = rnd(2, 6);
        vector<set<ll>> box(n), bb(n);
        rep(i, n) rep(k, rnd(0, 4))
        {
            ll x = rnd(0, 6);
            box[i].insert(x), bb[i].insert(x);
        }
        rep(q, 15)
        {
            ll a = rnd(0, n - 1), b = rnd(0, n - 1);
            if (a == b)
                continue;
#include "pattern/merge_small_0.inc"
            for (ll x : bb[a]) bb[b].insert(x);
            bb[a].clear();
            if (box != bb)
                fail("merge small");
        }
    }
    rep(it, 3000)
    {
        ll X = rnd(1, 12);
        vll dp(X + 1, 0);
        dp[0] = 1;
#include "pattern/knapsack_2.inc"
        vll items;
        rep(q, 20)
        {
            if (items.empty() || rnd(0, 2))
            {
                ll w = rnd(1, 8);
                items.pub(w);
                add(w);
            }
            else
            {
                ll i = rnd(0, (ll)items.size() - 1);
                del(items[i]);
                items.erase(items.begin() + i);
            }
            vll b(X + 1, 0);
            rep(mk, 1LL << items.size())
            {
                ll s = 0;
                rep(i, (ll)items.size()) if (mk >> i & 1) s += items[i];
                if (s <= X)
                    b[s]++;
            }
            if (dp != b)
                fail("knapsack del");
        }
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 7);
        vll a(n);
        rep(i, n) a[i] = rnd(1, 9);
        ll thr = rnd(1, 9);
        rep(mk, 1, 1LL << n)
        {
            vll v;
            ll s = 0, c = 0, pm = 0;
            rep(i, n) if (mk >> i & 1)
            {
                v.pub(a[i]);
                s += a[i] - thr;
                c++;
                pm += a[i] >= thr ? 1 : -1;
            }
            sort(all(v));
            ll med = v[(c - 1) / 2];
            (void)med;
            ll med_hi = v[c / 2];
            bool avg_ok = accumulate(all(v), 0LL) >= thr * c;
            if (avg_ok != (s >= 0))
                fail("avg transform");
            ll k = (c + 1) / 2;
            ll kth_small = v[k - 1];
            if ((kth_small >= thr) != (pm > 0))
                fail("median transform");
            (void)med_hi;
        }
    }
    cout << "ok snippets n" << lf;
    return 0;
}
