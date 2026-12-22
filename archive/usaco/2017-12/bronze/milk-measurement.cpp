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
    ifstream cin("measurement.in");
    ofstream cout("measurement.out");
#endif

    ll n; cin >> n;
    vector<tuple<ll, str, ll>> a(n);
    for (auto &[day, name, change] : a) cin >> day >> name >> change;
    sort(all(a), [](const auto &lhs, const auto &rhs) {
        return get<0>(lhs) < get<0>(rhs);
    });

    const array<str, 3> NAMES{"Bessie", "Elsie", "Mildred"};
    array<ll, 3> milk{7, 7, 7};
    array<bool, 3> leaders{true, true, true};
    ll ans = 0;
    for (const auto &[day, name, change] : a) {
        ll i = find(all(NAMES), name) - NAMES.begin();
        milk[i] += change;
        ll mx = *max_element(all(milk));
        array<bool, 3> next;
        for (ll j = 0; j < 3; j++) next[j] = (milk[j] == mx);
        if (next != leaders) { ans++; leaders = next; }
    }

    cout << ans << '\n';

    return 0;
}
