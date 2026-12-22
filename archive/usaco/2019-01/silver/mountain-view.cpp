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

bool covered(pll a, pll b) {
    return a.s - b.s >= abs(a.f - b.f);
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

#ifndef LOCAL
    ifstream cin("mountains.in");
    ofstream cout("mountains.out");
#endif

    ll n; cin >> n;
    vector<pll> a(n);
    for (auto &[x, y] : a) cin >> x >> y;

    ll ans = n;
    vector<bool> visible(n, true);
    for (ll i = 0; i + 1 < n; i++) {
        if (!visible[i]) continue;
        for (ll j = i + 1; j < n; j++) {
            if (visible[j] && covered(a[i], a[j])) {
                ans--;
                visible[j] = false;
            } elif (covered(a[j], a[i])) {
                ans--;
                visible[i] = false;
                break;
            }
        }
    }

    cout << ans << '\n';

    return 0;
}
