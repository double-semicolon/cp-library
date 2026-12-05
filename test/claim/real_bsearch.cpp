#include "base.h"
int main()
{
    for (ld target : {0.0L, 1.5L, 3.14159265358979L, 123456789.123L, 1999999999.5L})
    {
        auto f = [&](ld x) { return x <= target; };
        ld ok = 0, ng = 2e9;
        rep(t, 100)
        {
            ld mid = (ok + ng) / 2;
            (f(mid) ? ok : ng) = mid;
        }
        if (fabsl(ok - target) > 1e-9L)
        {
            cout << "NG real bsearch " << (double)target << endl;
            return 1;
        }
    }
    {
        double ok = 1e18, ng = 1e18 + 1024;
        ll cnt = 0;
        while (ng - ok > 1e-9 && cnt < 1000)
        {
            double mid = (ok + ng) / 2;
            (mid <= 1e18 + 300 ? ok : ng) = mid;
            cnt++;
        }
        cout << "eps loop iterations (capped 1000): " << cnt << lf;
    }
    cout << "ok real bsearch" << lf;
    return 0;
}
