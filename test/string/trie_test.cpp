#include "string/trie.h"

mt19937_64 rng(47);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

int main()
{
    rep(it, 3000)
    {
        char base = it % 3 == 0 ? 'a' : it % 3 == 1 ? 'A' : '0';
        ll k = base == '0' ? rnd(1, 10) : rnd(1, 4);
        if (it % 50 == 0 && base != '0')
            k = 26;
        Trie tr(base);
        vector<string> ss;
        auto gen = [&]()
        {
            ll len = rnd(0, 5);
            string s(len, base);
            rep(i, len) s[i] = base + rnd(0, k - 1);
            return s;
        };
        ll n = rnd(0, 12);
        set<string> pre;
        pre.insert("");
        vll ends;
        rep(i, n)
        {
            string s = gen();
            ss.push_back(s);
            ends.push_back(tr.add(s));
            rep(j, (ll)s.size() + 1) pre.insert(s.substr(0, j));
        }
        if (tr.size() != (ll)pre.size())
            fail("trie size");
        rep(q, 30)
        {
            string s = q < n ? ss[q] : gen();
            ll c = 0, f = 0;
            for (auto &x : ss)
            {
                if (x.size() >= s.size() && x.substr(0, s.size()) == s)
                    c++;
                if (x == s)
                    f++;
            }
            ll v = tr.find(s);
            if (c == 0 && !s.empty())
            {
                if (v != -1)
                    fail("trie find none");
                continue;
            }
            if (v == -1 || tr.cnt[v] != c || tr.fin[v] != f)
                fail("trie cnt fin");
            if (q < n && ends[q] != v)
                fail("trie add return");
        }
        ll lcp = 0;
        rep(i, n) rep(j, i + 1, n)
        {
            ll l = 0;
            while (l < (ll)min(ss[i].size(), ss[j].size()) && ss[i][l] == ss[j][l])
                l++;
            lcp += l;
        }
        ll got = 0;
        rep(v, 1, tr.size()) got += tr.cnt[v] * (tr.cnt[v] - 1) / 2;
        if (got != lcp)
            fail("trie lcp sum");
    }
    rep(it, 3000)
    {
        bool two = it % 2 == 0;
        ll k = two ? 2 : rnd(1, 3);
        TrieK<2> t2('0');
        Trie t26;
        multiset<string> ms;
        vector<string> ss;
        auto gen = [&]()
        {
            ll len = rnd(0, 4);
            string s(len, two ? '0' : 'a');
            rep(i, len) s[i] += rnd(0, k - 1);
            return s;
        };
        rep(q, 40)
        {
            ll ty = rnd(0, 2);
            if (ty == 0 || ms.empty())
            {
                string s = gen();
                ms.insert(s);
                ss.push_back(s);
                if (two)
                    t2.add(s);
                else
                    t26.add(s);
            }
            else if (ty == 1)
            {
                ll i = rnd(0, (ll)ss.size() - 1);
                string s = ss[i];
                ss.erase(ss.begin() + i);
                ms.erase(ms.find(s));
                if (two)
                    t2.erase(s);
                else
                    t26.erase(s);
            }
            string s = gen();
            ll c = 0, f = 0;
            for (auto &x : ms)
            {
                if (x.size() >= s.size() && x.substr(0, s.size()) == s)
                    c++;
                if (x == s)
                    f++;
            }
            ll v = two ? t2.find(s) : t26.find(s);
            ll gc = v == -1 ? 0 : two ? t2.cnt[v] : t26.cnt[v];
            ll gf = v == -1 ? 0 : two ? t2.fin[v] : t26.fin[v];
            if (gc != c || gf != f)
                fail("trie erase");
        }
    }
    if (sizeof(array<int, 2>) != 8 || sizeof(array<int, 26>) != 104)
        fail("trie node size");
    cout << "ok Trie" << lf;
    return 0;
}
