#include "math/divs.h"

int main()
{
    rep(a, -60, 61) rep(b, -12, 13)
    {
        if (b == 0)
            continue;
        ld q = (ld)a / b;
        if (floor_div(a, b) != (ll)floorl(q) || ceil_div(a, b) != (ll)ceill(q))
        {
            cout << "NG divs " << a << " " << b << endl;
            return 1;
        }
    }
    if (floor_div(-1000000000000000001LL, 10) != -100000000000000001LL || ceil_div(1000000000000000001LL, 10) != 100000000000000001LL)
    {
        cout << "NG divs big" << endl;
        return 1;
    }
    cout << "ok divs" << lf;
    return 0;
}
