// 上位 K 個の和：値を出し入れしながら、大きいほうから K 個の合計を保つ
#pragma once
#include "../base.h"

struct TopK
{
    ll k, tot;
    multiset<ll> hi, lo;
    explicit TopK(ll k_) : k(k_), tot(0) {}
    void fix()
    {
        while ((ll)hi.size() < k && !lo.empty())
        {
            auto it = std::prev(lo.end());
            tot += *it;
            hi.insert(*it);
            lo.erase(it);
        }
        while ((ll)hi.size() > k)
        {
            auto it = hi.begin();
            tot -= *it;
            lo.insert(*it);
            hi.erase(it);
        }
        while (!hi.empty() && !lo.empty() && *hi.begin() < *lo.rbegin())
        {
            ll a = *hi.begin(), b = *lo.rbegin();
            hi.erase(hi.begin());
            lo.erase(std::prev(lo.end()));
            hi.insert(b);
            lo.insert(a);
            tot += b - a;
        }
    }
    void insert(ll x)
    {
        lo.insert(x);
        fix();
    }
    void erase(ll x)
    {
        auto it = hi.find(x);
        if (it != hi.end())
        {
            tot -= x;
            hi.erase(it);
        }
        else
        {
            lo.erase(lo.find(x));
        }
        fix();
    }
    ll size() const
    {
        return hi.size() + lo.size();
    }
};
