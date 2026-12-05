#include "base.h"
mt19937_64 rng(79);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
int main()
{
    rep(it, 5000)
    {
        ll h0 = rnd(1, 6), w0 = rnd(1, 6);
        vs s0(h0, string(w0, '.'));
        rep(i, h0) rep(j, w0) if (rnd(0, 2) == 0) s0[i][j] = '#';
        ll h = h0 + 2, w = w0 + 2;
        vs s(h, string(w, '.'));
        rep(i, h0) rep(j, w0) s[i + 1][j + 1] = s0[i][j];
        ll sy = 0, sx = 0;
#include "pattern/grid_bfs_0.inc"
        rep(i, h0) rep(j, w0) if (s0[i][j] == '.')
        {
            vector<vector<char>> vis(h0, vector<char>(w0, 0));
            vpll st = {{i, j}};
            vis[i][j] = 1;
            bool out = false;
            while (!st.empty())
            {
                auto [y, x] = st.back();
                st.pop_back();
                if (y == 0 || y == h0 - 1 || x == 0 || x == w0 - 1) out = true;
                rep(k, 4)
                {
                    ll ny = y + dy[k], nx = x + dx[k];
                    if (ny < 0 || ny >= h0 || nx < 0 || nx >= w0 || s0[ny][nx] == '#' || vis[ny][nx]) continue;
                    vis[ny][nx] = 1;
                    st.pub({ny, nx});
                }
            }
            if (out != (d[i + 1][j + 1] != -1))
            {
                cout << "NG enclosed" << endl;
                return 1;
            }
        }
    }
    cout << "ok grid padding" << lf;
    return 0;
}
