#include "base.h"
#include "math/comb.h"
#include <atcoder/modint>
using mint = atcoder::modint998244353;
#define CHK(c) if (!(c)) { cout << "NG " << #c << endl; return 1; }
int main()
{
    const ll P = 998244353;
    ll n = 4;
    mint x = 5;
    x += 3;
    x -= 10;
    x *= 7;
    x /= 2;
    mint y = x.pow(10);
    mint z = x.inv();
    vector<mint> dp(n);
    ll ex = ((5 + 3 - 10) % P + P) % P * 7 % P * mpow(2, P - 2, P) % P;
    CHK(x.val() == ex);
    CHK(y.val() == mpow(ex, 10, P));
    CHK((z * x).val() == 1);
    rep(i, n) CHK(dp[i].val() == 0);
    CHK(x != y || x == y);
    Comb cb(10);
    mint w = x * cb.C(5, 2);
    CHK(w.val() == ex * 10 % P);
    mint w2 = 3 * x + 1LL;
    CHK(w2.val() == (3 * ex + 1) % P);
    {
        using dm = atcoder::modint;
        dm::set_mod(7);
        dm a = 10;
        CHK(a.val() == 3);
        atcoder::modint1000000007 b = -1;
        CHK(b.val() == 1000000006);
    }
    ostringstream os;
    os << x.val() << lf;
    cout << "ok modint" << lf;
    return 0;
}
