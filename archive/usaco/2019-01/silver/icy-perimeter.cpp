#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;
typedef pair<ll, ll> pll;
typedef long double ld;
typedef complex<ld> cd;
typedef pair<ld, ld> pld;
typedef char ch;
typedef string str;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

#include <bits/extc++.h>
using namespace __gnu_pbds;

template<typename T>
using indexed_set = tree<
    T,
    null_type,
    less<T>,
    rb_tree_tag,
    tree_order_statistics_node_update>;
// s.order_of_key(x) -> number of elements < x
// s.find_by_order(x) -> iterator to the x-th element (0-indexed)

#pragma GCC target("popcnt,lzcnt")
// __builtin_popcount(x) -> number of set bits
// __builtin_clz(x) -> number of leading zeros
// for ll, use __builtin_popcountll, __builtin_clzll

#define pb push_back
#define elif else if
#define sz(C) (ll) C.size()
#define all(C) C.begin(), C.end()
#define flip(C) reverse(all(C))
#define ssort(C) sort(all(C))
#define rsort(C) sort(all(C), greater<>())
#define f first
#define s second

#ifdef LOCAL
#include "tester.cpp"
#define main test_main
extern istringstream fin;
extern ostringstream fout;
string test_file_name = "tests";
#define cin fin
#define cout fout
#endif

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

#ifndef LOCAL
    ifstream cin("perimeter.in");
    ofstream cout("perimeter.out");
#endif

    ll n; cin >> n;
    vector<str> g(n);
    for (str &row : g) cin >> row;

    const pll DIRS[] = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};
    vector<vector<bool>> seen(n, vector<bool>(n));
    pll ans{0, 0};

    for (ll y = 0; y < n; y++) {
        for (ll x = 0; x < n; x++) {
            if (g[y][x] != '#' || seen[y][x]) continue;
            vector<pll> st{{y, x}};
            seen[y][x] = true;
            ll area = 0, perimeter = 0;
            while (!st.empty()) {
                auto [r, c] = st.back();
                st.pop_back();
                area++;
                for (auto [dy, dx] : DIRS) {
                    ll nr = r + dy, nc = c + dx;
                    if (nr < 0 || nr >= n || nc < 0 || nc >= n || g[nr][nc] != '#') {
                        perimeter++;
                    } elif (!seen[nr][nc]) {
                        seen[nr][nc] = true;
                        st.pb({nr, nc});
                    }
                }
            }
            if (area > ans.f || (area == ans.f && perimeter < ans.s)) ans = {area, perimeter};
        }
    }

    cout << ans.f << ' ' << ans.s << '\n';

    return 0;
}
