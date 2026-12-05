// Z アルゴリズム：各位置から始まる部分が、全体の先頭と何文字一致するか
#pragma once
#include "../base.h"

template <class T>
vll z_algo(const T &s)
{
    ll n = s.size();
    vll z(n, 0);
    if (n == 0)
        return z;
    z[0] = n;
    ll l = 0, r = 0;
    rep(i, 1, n)
    {
        if (i < r)
            z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]])
            z[i]++;
        if (i + z[i] > r)
        {
            l = i;
            r = i + z[i];
        }
    }
    return z;
}
