#include "math/prime.h"

void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

int main()
{
    {
        vll mf = min_factor(20000);
        rep(n, 0, 20001)
        {
            ll sp = 0;
            for (ll d = 2; d <= n && !sp; d++)
                if (n % d == 0)
                    sp = d;
            if (mf[n] != sp)
                fail("min_factor");
            if (n >= 1 && factorize(n, mf) != factorize(n))
                fail("factorize with table");
        }
        if (min_factor(0).size() != 2 || min_factor(-5).size() != 2)
            fail("min_factor small");
    }
    vll ps;
    rep(n, -3, 3001)
    {
        bool p = n >= 2;
        rep(d, 2, n) if (n % d == 0) p = false;
        if (is_prime(n) != p)
            fail("is_prime");
        if (p)
            ps.push_back(n);
        if (n >= 0 && primes(n) != ps)
            fail("primes");
        if (n < 1)
            continue;
        vll ds;
        rep(d, 1, n + 1) if (n % d == 0) ds.push_back(d);
        if (divisors(n) != ds)
            fail("divisors");
        vpll f = factorize(n);
        ll x = 1, last = 1;
        for (auto [q, e] : f)
        {
            bool qp = q >= 2;
            rep(d, 2, q) if (q % d == 0) qp = false;
            if (!qp || q <= last || e < 1)
                fail("factorize prime");
            last = q;
            rep(i, e) x *= q;
        }
        if (x != n)
            fail("factorize product");
    }
    if (!is_prime(999999999989LL) || is_prime(999999999989LL * 1) == false || is_prime(1000000000000LL))
        fail("big prime");
    if (factorize(1000000000000LL) != vpll{{2, 12}, {5, 12}} || factorize(999999999989LL) != vpll{{999999999989LL, 1}})
        fail("big factorize");
    if ((ll)divisors(1000000000000LL).size() != 169 || (ll)primes(1000000).size() != 78498)
        fail("big count");
    cout << "ok prime" << lf;
    return 0;
}
