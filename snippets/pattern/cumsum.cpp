vll s(n + 1);
rep(i, n) s[i + 1] = s[i] + a[i];
ll x = s[r] - s[l];
