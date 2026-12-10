#include "string/zalgo.h"
mt19937_64 rng(77);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cerr << "NG " << s << endl;
    exit(1);
}
bool pal(const string &s)
{
    string r = s;
    reverse(all(r));
    return r == s;
}
string f_pal(string s)
{
#include "src/string/zalgo_2.inc"
    return t;
}
void f_cat(vector<string> &v)
{
#include "pattern/exchange_order_2.inc"
}
int main()
{
    rep(it, 20000)
    {
        ll n = rnd(1, 10), c = rnd(1, 3);
        string s(n, 'a');
        rep(i, n) s[i] = 'a' + rnd(0, c - 1);
        string t = f_pal(s), e;
        rep(k, n)
        {
            string u = s.substr(0, k);
            reverse(all(u));
            if (pal(s + u))
            {
                e = s + u;
                break;
            }
        }
        if (t != e) fail("shortest palindrome");
        string r = s;
        reverse(all(r));
        vll z = z_algo(s + "$" + r);
        ll k = 0;
        while (z[n + 1 + k] < n - k) k++;
        string t2 = r.substr(0, k) + s, e2;
        rep(j, n)
        {
            string u = r.substr(0, j);
            if (pal(u + s))
            {
                e2 = u + s;
                break;
            }
        }
        if (t2 != e2) fail("shortest palindrome front");
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 6), c = rnd(1, 2);
        vector<string> v(n);
        rep(i, n)
        {
            ll m = rnd(1, 4);
            v[i] = string(m, 'a');
            rep(j, m) v[i][j] = 'a' + rnd(0, c);
        }
        vector<string> w = v;
        f_cat(w);
        string g;
        for (auto &x : w) g += x;
        vll id(n);
        iota(all(id), 0LL);
        string e;
        bool st = true;
        do
        {
            string u;
            rep(i, n) u += v[id[i]];
            if (st || u < e) e = u;
            st = false;
        } while (next_permutation(all(id)));
        if (g != e) fail("concat min");
    }
    for (ll N = 1; N <= 300; N++)
    {
        ll a = 0, b = 0;
        for (ll x = -N - 1; x <= N + 1; x++)
            for (ll y = -N - 1; y <= N + 1; y++)
                if (x * x - y * y == N) a++;
        for (ll d = -N; d <= N; d++)
        {
            if (d == 0 || N % d != 0) continue;
            ll q = N / d;
            if ((d + q) % 2 != 0) continue;
            b++;
        }
        if (a != b) fail("square diff");
    }
    for (ll X = 1; X <= 200; X++)
    {
        set<ll> a, b;
        for (ll n = 1; n <= 4 * X + 5; n++)
        {
            ll v = n * n + n + X, m = (ll)sqrtl((ld)v);
            while (m * m > v) m--;
            while ((m + 1) * (m + 1) <= v) m++;
            if (m * m == v) a.insert(n);
        }
        ll N = 4 * X - 1;
        for (ll d = 1; d * d <= N; d++)
        {
            if (N % d != 0) continue;
            ll q = N / d;
            ll n4 = q - d - 2;
            if (n4 > 0 && n4 % 4 == 0) b.insert(n4 / 4);
        }
        if (a != b) fail("sqrt form");
    }
    rep(p, 9) rep(q, 9)
    {
        vector<vll> C(20, vll(20));
        rep(i, 20)
        {
            C[i][0] = 1;
            for (ll j = 1; j <= i; j++) C[i][j] = C[i - 1][j - 1] + C[i - 1][j];
        }
        ll a = 0;
        for (ll k = 1; k <= 9; k++) a += C[p][k - 1] * C[q][k];
        if (a != C[p + q][p + 1]) fail("vandermonde");
        rep(m, 17)
        {
            ll b = 0;
            rep(k, m + 1) if (k <= p && m - k <= q) b += C[p][k] * C[q][m - k];
            if (b != C[p + q][m]) fail("vandermonde2");
        }
    }
    rep(it, 300)
    {
        const ll P = 998244353;
        auto pw = [&](ll x, ll e)
        {
            ll r = 1;
            x %= P;
            while (e > 0)
            {
                if (e & 1) r = r * x % P;
                x = x * x % P;
                e >>= 1;
            }
            return r;
        };
        ll m = rnd(1, 6), A = 1, B = 0, c = 0, S = 0;
        vll in(m), st(m), val(m);
        rep(q, 60)
        {
            ll ty = rnd(0, 2), i = rnd(0, m - 1);
            if (ty == 0)
            {
                ll a = rnd(0, 3) == 0 ? P - 1 : rnd(1, P - 1), b = rnd(0, P - 1);
                A = a * A % P;
                B = (a * B + b) % P;
                S = (a * S + b * c) % P;
                rep(j, m) if (in[j]) val[j] = (a * val[j] + b) % P;
            }
            else if (!in[i])
            {
                ll v = rnd(0, P - 1);
                in[i] = 1;
                val[i] = v;
                st[i] = (v - B + P) % P * pw(A, P - 2) % P;
                c++;
                S = (S + v) % P;
            }
            else
            {
                ll v = (A * st[i] + B) % P;
                if (v != val[i]) fail("affine value");
                in[i] = 0;
                c--;
                S = (S - v + P) % P;
            }
            ll e = 0;
            rep(j, m) if (in[j]) e = (e + val[j]) % P;
            if (e != S) fail("affine sum");
        }
    }
    rep(it, 3000)
    {
        ll n = rnd(2, 5), K = rnd(1, n);
        vector<string> v(n);
        rep(i, n)
        {
            ll m = rnd(1, 3);
            v[i] = string(m, 'a');
            rep(j, m) v[i][j] = 'a' + rnd(0, 1);
        }
        vector<string> w = v;
        f_cat(w);
        vll id(n);
        iota(all(id), 0LL);
        vector<string> ls;
        string e;
        bool st = true;
        do
        {
            string u, u2;
            rep(i, n) u += v[id[i]];
            ls.pub(u);
            rep(i, K) u2 += v[id[i]];
            if (st || u2 < e) e = u2;
            st = false;
        } while (next_permutation(all(id)));
        sort(all(ls));
        vector<vector<string>> dp(n + 1, vector<string>(K + 1, "~"));
        dp[n][0] = "";
        for (ll i = n - 1; i >= 0; i--)
            rep(j, K + 1)
            {
                dp[i][j] = dp[i + 1][j];
                if (j >= 1 && dp[i + 1][j - 1] != "~") dp[i][j] = min(dp[i][j], w[i] + dp[i + 1][j - 1]);
            }
        if (dp[0][K] != e) fail("choose K concat");
        bool eq = false;
        rep(i, n - 1) if (w[i] + w[i + 1] == w[i + 1] + w[i]) eq = true;
        auto cat = [&](vector<string> x)
        {
            string u;
            for (auto &y : x) u += y;
            return u;
        };
        string g = cat(w);
        if (!eq)
        {
            vector<string> x = w;
            swap(x[n - 1], x[n - 2]);
            g = cat(x);
            if (n >= 3)
            {
                x = w;
                swap(x[n - 2], x[n - 3]);
                g = min(g, cat(x));
            }
        }
        if (g != ls[1]) fail("second concat");
    }
    cout << "ok fix_misc" << lf;
    return 0;
}
