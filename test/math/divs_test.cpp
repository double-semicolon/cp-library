#include "math/divs.h"

int main()
{
    rep(a, -60, 61) rep(b, -12, 13)
    {
        if (b == 0)
            continue;
        ld q = (ld)a / b;
        if (fdiv(a, b) != (ll)floorl(q) || cdiv(a, b) != (ll)ceill(q))
        {
            cout << "NG divs " << a << " " << b << endl;
            return 1;
        }
    }
    if (fdiv(-1000000000000000001LL, 10) != -100000000000000001LL || cdiv(1000000000000000001LL, 10) != 100000000000000001LL)
    {
        cout << "NG divs big" << endl;
        return 1;
    }
    cout << "ok divs" << lf;
    return 0;
}
