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

const ll MOD = 998244353;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    vector<ll> fact(1e5 + 1, 1);
    for (ll i = 1; i <= 1e5; i++) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }

    ll t; cin >> t;
    while (t--) {
        ll n; cin >> n;
        map<pll, ll> blocks;
        for (ll i = 0; i < n; i++) {
            ll x, y; cin >> x >> y;
            if (x > y) swap(x, y);
            blocks[{x, y}]++;
        }
        ll ans = 1;
        ll prev_x = 0, prev_y = 0;
        for (auto [block, cnt] : blocks) {
            auto [x, y] = block;
            if (x < prev_x || y < prev_y) {
                ans = 0;
                break;
            }
            if (prev_x && prev_y) {
                if (prev_x != prev_y) {
                    ll tmp = ans;
                    ans = (ans * (x - prev_x + 1)) % MOD;
                    ans = (ans * (y - prev_y + 1)) % MOD;
                    tmp = (tmp * max(0LL, x - prev_y + 1)) % MOD;
                    tmp = (tmp * max(0LL, y - prev_x + 1)) % MOD;
                    ans = (ans + tmp) % MOD;
                } else {
                    ans = (ans * (x - prev_x + 1)) % MOD;
                    ans = (ans * (y - prev_y + 1)) % MOD;
                }
            }
            ans = (ans * fact[cnt]) % MOD;
            prev_x = x;
            prev_y = y;
        }
        if (prev_x != prev_y) ans = (2 * ans) % MOD;
        cout << ans << '\n';
    }

    return 0;
}
