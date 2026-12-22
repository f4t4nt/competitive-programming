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
    ifstream cin("billboard.in");
    ofstream cout("billboard.out");
#endif

    array<array<ll, 4>, 2> boards;
    for (auto &[x1, y1, x2, y2] : boards) cin >> x1 >> y1 >> x2 >> y2;
    ll tx1, ty1, tx2, ty2; cin >> tx1 >> ty1 >> tx2 >> ty2;

    ll area = 0;
    for (auto [x1, y1, x2, y2] : boards) {
        for (ll x = x1; x < x2; x++) {
            if (x < tx1 || x >= tx2) { area += y2 - y1; continue; }
            for (ll y = y1; y < y2; y++) if (y < ty1 || y >= ty2) area++;
        }
    }

    cout << area << '\n';

    return 0;
}
