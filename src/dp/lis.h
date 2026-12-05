// 最長増加部分列：各位置で終わる増加部分列の、一番長い長さ
#pragma once
#include "../base.h"

vll lis(const vll &a, bool strict = true)
{
    vll t, res;
    for (ll x : a)
    {
        auto it = strict ? lower_bound(t.begin(), t.end(), x) : upper_bound(t.begin(), t.end(), x);
        res.push_back(it - t.begin() + 1);
        if (it == t.end())
            t.push_back(x);
        else
            *it = x;
    }
    return res;
}
