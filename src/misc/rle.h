// ランレングス圧縮：同じ値が続く所を {値, 個数} にまとめる
#pragma once
#include "../base.h"

template <class T>
vector<pair<typename T::value_type, ll>> rle(const T &a)
{
    vector<pair<typename T::value_type, ll>> res;
    for (const auto &x : a)
    {
        if (!res.empty() && res.back().first == x)
            res.back().second++;
        else
            res.push_back({x, 1});
    }
    return res;
}
