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
    ifstream cin("homework.in");
    ofstream cout("homework.out");
#endif

    ll n; cin >> n;
    vector<ll> a(n), mn(n), ans;
    for (ll &x : a) cin >> x;

    ll sum = accumulate(all(a), 0LL);
    mn[n - 1] = a[n - 1];
    for (ll i = n - 2; i >= 0; i--) mn[i] = min(a[i], mn[i + 1]);

    ld best = 0;
    for (ll k = 1; k < n - 1; k++) {
        sum -= a[k - 1];
        if (a[k] == mn[k + 1]) continue;
        ld avg = (ld) (sum - mn[k + 1]) / (n - k - 1);
        if (avg == best) ans.pb(k);
        elif (avg > best) { best = avg; ans = {k}; }
    }

    if (ans.empty()) {
        for (ll k = 1; k < n - 1; k++) cout << k << '\n';
    } else {
        for (ll k : ans) cout << k << '\n';
    }

    return 0;
}
