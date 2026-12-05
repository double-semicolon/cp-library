#include "base.h"
int main()
{
    mt19937_64 rng(3);
    rep(it, 200000)
    {
        ll n = it < 1000 ? it : (ll)(rng() % 4000000000000000000ULL);
        ll e = 0;
        while (e * e < n)
            e += max(1LL, (ll)((sqrtl((ld)n) - e) / 2));
        while (e > 0 && (e - 1) * (e - 1) >= n)
            e--;
#include "pattern/answer_bsearch_0.inc"
        if (ok != e)
        {
            cout << "NG " << n << " " << ok << " " << e << endl;
            return 1;
        }
    }
    cout << "ok bsearch" << lf;
}
