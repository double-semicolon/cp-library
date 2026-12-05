BIT bit(m);
ll inv = 0;
rep(i, n)
{
    inv += bit.prod(a[i] + 1, m);
    bit.add(a[i], 1);
}
