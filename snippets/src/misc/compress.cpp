#include "misc/compress.h"

Compress cp(a);
ll m = cp.size();
rep(i, n) a[i] = cp.id(a[i]);
