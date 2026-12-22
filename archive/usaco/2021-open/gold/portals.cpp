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

ll find_color(map<ll, ll> &par, ll c) {
    if (par[c] == c) return c;
    return par[c] = find_color(par, par[c]);
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    ll n; cin >> n;
    vector<ll> cost(n), color(4 * n);
    vector<array<ll, 4>> portal(n);
    vector<array<ll, 2>> ends(2 * n + 1, {-1, -1});
    for (ll i = 0; i < n; i++) {
        cin >> cost[i];
        for (ll j = 0; j < 4; j++) {
            ll p; cin >> p;
            portal[i][j] = p;
            if (ends[p][0] == -1) ends[p][0] = 4 * i + j;
            else ends[p][1] = 4 * i + j;
        }
    }

    set<pll> q;
    for (ll u = 0; u < 4 * n; u++) {
        color[u] = u / 2 + 1;
        q.insert({color[u], u});
    }
    auto enqueue = [&](ll u, ll c) {
        if (color[u] <= c) return;
        q.erase({color[u], u});
        color[u] = c;
        q.insert({c, u});
    };
    while (!q.empty()) {
        auto [c, u] = *q.begin();
        q.erase(q.begin());
        enqueue(u ^ 1, c);
        auto [a, b] = ends[portal[u / 4][u % 4]];
        enqueue((u == a ? b : a), c);
    }

    map<ll, ll> par;
    set<pll> edges;
    for (ll i = 0; i < n; i++) {
        ll a = color[4 * i + 1], b = color[4 * i + 2];
        if (a == b) continue;
        par[a] = a, par[b] = b;
        edges.insert({cost[i], i});
    }
    ll ans = 0;
    for (auto [c, i] : edges) {
        ll a = find_color(par, color[4 * i + 1]),
            b = find_color(par, color[4 * i + 2]);
        if (a == b) continue;
        ans += c;
        par[max(a, b)] = min(a, b);
    }
    cout << ans << '\n';

    return 0;
}
