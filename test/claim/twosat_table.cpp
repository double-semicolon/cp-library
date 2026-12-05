#include "graph/twosat.h"
int main()
{
    rep(mk, 4)
    {
        bool a = mk & 1, b = mk >> 1 & 1;
        auto chk = [&](vector<array<ll, 4>> cs)
        {
            bool ok = true;
            for (auto &c : cs)
                if ((ll)a != c[1] && (ll)b != c[3])
                    ok = false;
            return ok;
        };
        bool e1 = chk({{0, 0, 1, 0}}) == !(a && b);
        bool e2 = chk({{0, 0, 1, 1}}) == (!a || b);
        bool e4 = chk({{0, 1, 1, 0}, {0, 0, 1, 1}}) == (a == b);
        bool e5 = chk({{0, 1, 1, 1}, {0, 0, 1, 0}}) == (a != b);
        if (!e1 || !e2 || !e4 || !e5)
        {
            cout << "NG table" << endl;
            return 1;
        }
    }
    TwoSat ts(1);
    ts.add(0, true, 0, true);
    cout << (ts.solve() && ts.ans[0] == 1 ? "ok twosat table" : "NG must") << lf;
    return 0;
}
