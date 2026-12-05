// ダブリング：「次の行き先」が決まっている移動を K 回くり返した先
#pragma once
#include "../base.h"

struct Doubling
{
    ll lg;
    vvll nx;
    explicit Doubling(const vll &to, ll maxk = 1000000000000000000LL)
    {
        ll n = to.size();
        lg = 1;
        while ((1LL << lg) <= maxk)
            lg++;
        nx.assign(lg, to);
        rep(k, lg - 1) rep(v, n) nx[k + 1][v] = nx[k][v] == -1 ? -1 : nx[k][nx[k][v]];
    }
    ll jump(ll v, ll k) const
    {
        rep(i, lg)
        {
            if (v == -1)
                break;
            if (k >> i & 1)
                v = nx[i][v];
        }
        return v;
    }
};
