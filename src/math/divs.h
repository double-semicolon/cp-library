// 割り算の切り捨て・切り上げ：負の数でも正しい向きに丸める
#pragma once
#include "../base.h"

ll floor_div(ll a, ll b)
{
    return a / b - ((a % b != 0) && ((a < 0) != (b < 0)));
}

ll ceil_div(ll a, ll b)
{
    return a / b + ((a % b != 0) && ((a < 0) == (b < 0)));
}
