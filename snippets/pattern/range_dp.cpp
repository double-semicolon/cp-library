vll dp(n + 1), s(n + 2);
dp[0] = 1, s[1] = 1;
rep(i, 1, n + 1)
{
    dp[i] = (s[i] - s[max(0LL, i - k)] + MOD) % MOD;
    s[i + 1] = (s[i] + dp[i]) % MOD;
}

SegTree<M_Max> seg(vll(m, 0));
rep(i, n)
{
    ll x = seg.prod(max(0LL, a[i] - k), min(m, a[i] + k + 1)) + 1;
    seg.chop(a[i], x);
}
ll ans = seg.all_prod();
