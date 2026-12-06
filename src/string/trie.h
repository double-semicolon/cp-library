// トライ木：たくさんの文字列を、先頭が共通な部分をまとめて持つ
#pragma once
#include "../base.h"

template <int K>
struct TrieK
{
    char base;
    vector<array<int, K>> nx;
    vll cnt, fin;
    explicit TrieK(char base_ = 'a') : base(base_)
    {
        make();
    }
    ll make()
    {
        array<int, K> a;
        a.fill(-1);
        nx.push_back(a);
        cnt.push_back(0);
        fin.push_back(0);
        return (ll)nx.size() - 1;
    }
    ll add(const string &s)
    {
        ll v = 0;
        cnt[0]++;
        for (char ch : s)
        {
            ll c = ch - base;
            if (nx[v][c] == -1)
            {
                ll u = make();
                nx[v][c] = u;
            }
            v = nx[v][c];
            cnt[v]++;
        }
        fin[v]++;
        return v;
    }
    void erase(const string &s)
    {
        ll v = 0;
        cnt[0]--;
        for (char ch : s)
        {
            v = nx[v][ch - base];
            cnt[v]--;
        }
        fin[v]--;
    }
    ll find(const string &s) const
    {
        ll v = 0;
        for (char ch : s)
        {
            v = nx[v][ch - base];
            if (v == -1)
                return -1;
        }
        return v;
    }
    ll size() const
    {
        return nx.size();
    }
};
using Trie = TrieK<26>;
