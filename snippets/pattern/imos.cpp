vll d(n + 1);
rep(i, m) d[l[i]] += x[i], d[r[i]] -= x[i];
rep(i, n) d[i + 1] += d[i];
