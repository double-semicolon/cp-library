#include "base.h"
mt19937_64 rng(71);
int main()
{
    rep(it, 5000)
    {
        ll n = rng() % 8 + 1;
        vll p(n), q(n);
        iota(all(p), 0);
        iota(all(q), 0);
        shuffle(all(p), rng);
        shuffle(all(q), rng);
#include "pattern/perm_cycle_1.inc"
        rep(i, n)
        {
            if (inv[p[i]] != i || p[inv[i]] != i || r[i] != p[q[i]])
            {
                cout << "NG perm" << endl;
                return 1;
            }
        }
    }
    cout << "ok snippets perm ops" << lf;
    return 0;
}
