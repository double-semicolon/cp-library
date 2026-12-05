vvpll qs(n + 1);
rep(i, q) qs[r[i]].pub({l[i], i});
BIT bit(n);
vll last(c, -1), ans(q);
rep(i, n)
{
    if (last[a[i]] != -1)
        bit.add(last[a[i]], -1);
    last[a[i]] = i;
    bit.add(i, 1);
    for (auto [lq, id] : qs[i + 1])
        ans[id] = bit.prod(lq, i + 1);
}
