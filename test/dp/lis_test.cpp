#include "dp/lis.h"
#include "misc/rle.h"

mt19937_64 rng(16);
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
        ll n = rnd(0, 12);
        vll a(n);
        rep(i, n) a[i] = rnd(-4, 4);
        rep(st, 2)
        {
            vll e(n, 1);
            rep(i, n) rep(j, i) if (st ? a[j] < a[i] : a[j] <= a[i]) e[i] = max(e[i], e[j] + 1);
            if (lis(a, st) != e)
                fail("lis");
        }
        if (lis(a) != lis(a, true))
            fail("lis default");
        auto r = rle(a);
        vll b;
        rep(i, (ll)r.size())
        {
            if (r[i].second < 1 || (i && r[i].first == r[i - 1].first))
                fail("rle run");
            rep(j, r[i].second) b.push_back(r[i].first);
        }
        if (a != b)
            fail("rle");
    }
    auto r = rle(string("aabbbc"));
    if (r != vector<pair<char, ll>>{{'a', 2}, {'b', 3}, {'c', 1}})
        fail("rle string");
    cout << "ok lis rle" << lf;
    return 0;
}
