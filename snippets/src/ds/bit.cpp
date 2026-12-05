#include "ds/bit.h"

BIT bit(n);
rep(i, n) bit.add(i, a[i]);

bit.add(p, x);
ll s = bit.prod(l, r);

BIT bit(n + 1);

bit.add(l, x);
bit.add(r, -x);
ll v = a[p] + bit.pre(p + 1);
