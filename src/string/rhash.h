// ローリングハッシュ：部分文字列どうしが等しいかを O(1) で比べる
#pragma once
#include "../base.h"

struct RHash
{
    static constexpr ull MH = (1ULL << 61) - 1;
    static ull mul(ull a, ull b)
    {
        return (ull)((__uint128_t)a * b % MH);
    }
    static ull base()
    {
        static ull b = (ull)chrono::steady_clock::now().time_since_epoch().count() % (MH - 1000) + 500;
        return b;
    }
    vector<ull> h, pw;
    template <class T>
    explicit RHash(const T &s) : h(s.size() + 1, 0), pw(s.size() + 1, 1)
    {
        rep(i, (ll)s.size())
        {
            ll x = s[i];
            ull c = x < 0 ? MH - (ull)(-(x % (ll)MH)) : (ull)(x % (ll)MH) + 1;
            h[i + 1] = (mul(h[i], base()) + c) % MH;
            pw[i + 1] = mul(pw[i], base());
        }
    }
    ull get(ll l, ll r) const
    {
        return (h[r] + MH - mul(h[l], pw[r - l])) % MH;
    }
};
