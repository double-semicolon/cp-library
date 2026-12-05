// 共通の型とマクロ：解答のテンプレートと同じ内容
#pragma once
#include <bits/stdc++.h>
using namespace std;

#ifndef rep
// clang-format off
#define lf "\n"
#define mp make_pair
#define fi first
#define se second
#define pub push_back
#define pob pop_back

using ll = long long; using ld = long double; using ull = unsigned long long;
using vll = vector<ll>; using vvll = vector<vll>; using vvvll = vector<vvll>;
using vld = vector<ld>; using vvld = vector<vld>; using vvvld = vector<vvld>;
using vs = vector<string>; using vvs = vector<vs>; using vvvs = vector<vvs>;
using vb = vector<bool>; using vvb = vector<vb>;
using qll = queue<ll>; using dqll = deque<ll>; using sll = stack<ll>;
using pll = pair<ll,ll>; using vpll = vector<pll>; using vvpll = vector<vpll>;

template <typename T> vector<T> makev(size_t n, T init) { return vector<T>(n, init); }
template <typename T, typename... Args> auto makev(size_t n, Args... args) { return vector<decltype(makev<T>(args...))>(n, makev<T>(args...)); }
//auto v = makev<ll>(H, W, K, 0LL); でvvvll dp(H, vvll(W, vll(K, 0LL)))と同じ

#define _REP3_(i, a, b) for (ll i = (a); i < (ll)(b); i++)
#define _REP2_(i, n)    for (ll i = 0; i < (ll)(n); i++)
#define _REP_SEL_(_1, _2, _3, NAME, ...) NAME
#define rep(...) _REP_SEL_(__VA_ARGS__, _REP3_, _REP2_, ~)(__VA_ARGS__)
#define vin(v, n) rep(_i_, n) cin >> v.at(_i_)                         // 1次元vector入力
#define v2in(v1, v2, n) rep(_i_, n) cin >> v1.at(_i_) >> v2.at(_i_)
#define vvin(v, n, m) rep(_i_, n) rep(_j_, m) cin >> v.at(_i_).at(_j_) // 2次元vector入力
#define all(x) (x).begin(), (x).end()
#define rall(x) x.rbegin(), x.rend()
#define sum(v) accumulate(all(v), 0LL)                 // vector要素の総和（ll型で返る）
#define maxel(v) max_element(all(v))                   // 最大要素のイテレータを返す（値は*maxel(v)）
#define minel(v) min_element(all(v))                   // 最小要素のイテレータを返す（値は*minel(v)）
#define nexper(v) next_permutation(all(v)) // do{}while(nexper(v))で順列全探索　vはソート済み
#define popcnt(x) (ll)popcount((ull)x)

inline void clf() { cout << "\n"; }
inline void csp() { cout << " "; }
template<typename T> inline void clf(T ans) { cout << ans << "\n"; }
template<typename T> inline void csp(T ans) { cout << ans << " "; }
inline void cYes(bool x) { cout << (x ? "Yes" : "No") << "\n"; }
template<class T> inline bool chmax(T& a, T b) { if (a < b) { a = b; return true; } return false; } // a = max(a,b)
template<class T> inline bool chmin(T& a, T b) { if (a > b) { a = b; return true; } return false; } // a = min(a,b)

const ll MOD = 1000000007;
const ll INF = 2e18;
const ld PI = acos(-1);
// clang-format on
#endif
