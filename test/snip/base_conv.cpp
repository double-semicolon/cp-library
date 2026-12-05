#include "base.h"
#define CHK(c) if (!(c)) { cout << "NG " << #c << endl; return 1; }
string name(ll n)
{
#include "pattern/base_conv_2.inc"
    return t;
}
vll dig(ll x, ll b)
{
#include "pattern/base_conv_0.inc"
    return d;
}
ll rd(const vll &e, ll b)
{
#include "pattern/base_conv_1.inc"
    return v;
}
int main()
{
    rep(b, 2, 12) rep(x, 0, 3000)
    {
        vll d = dig(x, b);
        ll p = 1, s = 0;
        for (ll c : d)
        {
            CHK(0 <= c && c < b);
            s += c * p;
            p *= b;
        }
        CHK(s == x);
        CHK(d.empty() || d.back() != 0);
        reverse(all(d));
        CHK(rd(d, b) == x);
    }
    {
        vs nm;
        rep(len, 1, 4)
        {
            ll tot = 1;
            rep(i, len) tot *= 26;
            rep(x, tot)
            {
                string s(len, 'a');
                ll y = x;
                for (ll i = len - 1; i >= 0; i--) s[i] = (char)('a' + y % 26), y /= 26;
                nm.pub(s);
            }
        }
        rep(i, nm.size()) CHK(name(i + 1) == nm[i]);
    }
    {
        vll ev, zt;
        rep(x, 0, 200000)
        {
            string s = to_string(x);
            bool e = true, z = true;
            for (char c : s)
            {
                if ((c - '0') % 2) e = false;
                if (c != '0' && c != '2') z = false;
            }
            if (e) ev.pub(x);
            if (z && x > 0) zt.pub(x);
        }
        rep(k, 1, (ll)ev.size() + 1)
        {
            vll d = dig(k - 1, 5);
            reverse(all(d));
            for (ll &c : d) c *= 2;
            CHK(rd(d, 10) == ev[k - 1]);
        }
        rep(k, 1, (ll)zt.size() + 1)
        {
            vll d = dig(k, 2);
            reverse(all(d));
            for (ll &c : d) c *= 2;
            CHK(rd(d, 10) == zt[k - 1]);
        }
    }
    cout << "ok snippets base_conv" << lf;
    return 0;
}
