#include "base.h"
mt19937_64 rng(29);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
int main()
{
    rep(it, 5000)
    {
        ll n = rnd(1, 8);
        vll a(n);
        rep(i, n) a[i] = rnd(1, 30);
#include "pattern/prefix_suffix_0.inc"
        rep(i, n)
        {
            ll b = 0;
            rep(j, n) if (j != i) b = gcd(b, a[j]);
            if (b != ex[i])
            {
                cout << "NG gcd" << endl;
                return 1;
            }
        }
        rep(l, n + 1) rep(r, l, n + 1)
        {
            ll b = 0;
            rep(j, n) if (j < l || j >= r) b = gcd(b, a[j]);
            if (b != gcd(lt[l], rt[r]))
            {
                cout << "NG gcd range" << endl;
                return 1;
            }
        }
    }
#include "pattern/grid_rotate_0.inc"
#include "pattern/grid_rotate_1.inc"
    {
        vs a = {"ab", "cd", "ef"};
        vs e = {"eca", "fdb"};
        if (rot(a) != e || rot(rot(rot(rot(a)))) != a)
        {
            cout << "NG rot" << endl;
            return 1;
        }
    }
    rep(it, 20000)
    {
        ll h = rnd(1, 4), w = rnd(1, 4);
        vs a(h, string(w, '.')), b(h, string(w, '.'));
        rep(i, h) rep(j, w)
        {
            if (rnd(0, 2) == 0) a[i][j] = '#';
            if (rnd(0, 2) == 0) b[i][j] = '#';
        }
        if (rnd(0, 1))
        {
            ll di = rnd(-1, 1), dj = rnd(-1, 1);
            b.assign(h, string(w, '.'));
            bool in = true;
            rep(i, h) rep(j, w) if (a[i][j] == '#')
            {
                ll x = i + di, y = j + dj;
                if (x < 0 || x >= h || y < 0 || y >= w)
                    in = false;
                else
                    b[x][y] = '#';
            }
            if (!in) continue;
        }
        bool br = false;
        rep(di, -h, h + 1) rep(dj, -w, w + 1)
        {
            bool ok = true;
            ll ca = 0, cb = 0;
            rep(i, h) rep(j, w)
            {
                if (a[i][j] == '#') ca++;
                if (b[i][j] == '#') cb++;
                if (a[i][j] == '#')
                {
                    ll x = i + di, y = j + dj;
                    if (x < 0 || x >= h || y < 0 || y >= w || b[x][y] != '#') ok = false;
                }
            }
            if (ok && ca == cb) br = true;
        }
        if (br != (shape(a) == shape(b)))
        {
            cout << "NG shape" << endl;
            return 1;
        }
    }
    cout << "ok snippets prefix_suffix grid_rotate" << lf;
    return 0;
}
