// 座標圧縮：値を大小順の番号に置き換える
#pragma once
#include "../base.h"

struct Compress
{
    vll xs;
    explicit Compress(vll v) : xs(move(v))
    {
        sort(all(xs));
        xs.erase(unique(all(xs)), xs.end());
    }
    ll size() const { return xs.size(); }
    ll id(ll x) const { return lower_bound(all(xs), x) - xs.begin(); }
    ll val(ll i) const { return xs[i]; }
};
