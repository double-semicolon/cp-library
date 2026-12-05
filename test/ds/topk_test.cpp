#include "ds/topk.h"

mt19937_64 rng(19);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

int main()
{
    rep(it, 5000)
    {
        ll k = rnd(0, 6);
        TopK tk(k);
        vll v;
        rep(q, 40)
        {
            ll t = rnd(0, 5);
            if (t <= 2 || v.empty())
            {
                ll x = rnd(-9, 9);
                v.push_back(x);
                tk.insert(x);
            }
            else if (t <= 4)
            {
                ll i = rnd(0, (ll)v.size() - 1);
                tk.erase(v[i]);
                v.erase(v.begin() + i);
            }
            else
            {
                k = rnd(0, 6);
                tk.k = k;
                tk.fix();
            }
            sort(v.rbegin(), v.rend());
            ll s = 0;
            rep(i, min(k, (ll)v.size())) s += v[i];
            if (tk.tot != s || tk.size() != (ll)v.size())
                fail("topk sum");
            if ((ll)tk.hi.size() != min(k, (ll)v.size()))
                fail("topk size");
            if (k >= 1 && (ll)v.size() >= k && *tk.hi.begin() != v[k - 1])
                fail("topk kth");
        }
    }
    cout << "ok TopK" << lf;
    return 0;
}
