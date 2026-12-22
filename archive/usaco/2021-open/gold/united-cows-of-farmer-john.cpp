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

struct SortedTree;
queue<SortedTree *> pool;

struct SortedTree {
    pll key;
    ll count = 0, depth = 0;
    SortedTree *parent = nullptr, *child[2] = {};

    static SortedTree *new_node(pll item, SortedTree *parent) {
        auto node = pool.front();
        pool.pop();
        *node = {item, 1, 1, parent, {nullptr, nullptr}};
        return node;
    }

    ll child_count(ll dir) const {
        return (child[dir] ? child[dir]->count : 0);
    }

    ll child_depth(ll dir) const {
        return (child[dir] ? child[dir]->depth : 0);
    }

    void update_depth() {
        depth = max(child_depth(0), child_depth(1)) + 1;
    }

    ll count_after(pll item) const {
        if (!parent) return child[0]->count_after(item);
        if (item == key) return child_count(1);
        if (item < key) {
            ll after = (child[0] ? child[0]->count_after(item) : 0);
            return after + count - child_count(0);
        }
        return (child[1] ? child[1]->count_after(item) : 0);
    }

    void fix_child(ll dir, SortedTree *node) {
        auto old = child[dir];
        if (node != old) {
            if (node) node->parent = this;
            child[dir] = node;
            if (old->parent == this) pool.push(old);
        }
        if (child[dir] && child[dir]->count == 0) {
            pool.push(child[dir]);
            child[dir] = nullptr;
        }
        update_depth();
    }

    SortedTree *rotate(ll dir) {
        ll other = 1 - dir;
        auto root = child[dir];
        child[dir] = root->child[other];
        root->child[other] = this;
        parent = root;
        if (child[dir]) child[dir]->parent = this;

        update_depth();
        root->count = count;
        root->update_depth();
        count = child_count(0) + child_count(1) + 1;
        return root;
    }

    SortedTree *insert(pll item) {
        count++;

        // the sentinel holds the root in child[0]
        if (!parent) {
            if (child[0]) fix_child(0, child[0]->insert(item));
            else child[0] = new_node(item, this);
            update_depth();
            return this;
        }
        if (item == key) return this;

        ll dir = (item > key), other = 1 - dir;
        if (child[dir]) fix_child(dir, child[dir]->insert(item));
        else child[dir] = new_node(item, this);

        if (child_depth(dir) >= child_depth(other) + 2) {
            if ((item < child[dir]->key) != (item < key)) {
                child[dir] = child[dir]->rotate(other);
                child[dir]->parent = this;
                update_depth();
            }
            return rotate(dir);
        }

        update_depth();
        return this;
    }

    SortedTree *detach(ll dir, ll extreme) {
        auto node = child[dir]->pluck(extreme);
        node->parent = nullptr;
        if (child[dir] == node) {
            child[dir] = node->child[1 - extreme];
            if (child[dir]) child[dir]->parent = this;
        }
        update_depth();
        return node;
    }

    SortedTree *pluck(ll extreme) {
        if (child[extreme]) {
            count--;
            return detach(extreme, extreme);
        }
        count = 1;
        return this;
    }

    SortedTree *erase(pll item) {
        count--;
        if (!parent) {
            fix_child(0, child[0]->erase(item));
            return this;
        }
        if (item != key) {
            ll dir = (item > key);
            fix_child(dir, child[dir]->erase(item));
        } else {
            if (count > child_count(0) + child_count(1)) return this;
            if (child[0] && child[1]) {
                ll dir = (child[0]->count <= child[1]->count);
                auto node = detach(dir, 1 - dir);
                key = node->key;
                pool.push(node);
            } elif (child[0] || child[1]) {
                auto node = (child[0] ? child[0] : child[1]);
                key = node->key;
                count = node->count;
                depth = node->depth;
                for (ll dir = 0; dir < 2; dir++) {
                    child[dir] = node->child[dir];
                    if (child[dir]) child[dir]->parent = this;
                }
                pool.push(node);
            }
        }

        update_depth();
        return this;
    }
};

const ll MAXN = 2e5 + 3;
SortedTree store[MAXN];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    ll n; cin >> n;
    vector<ll> a(n), last(n + 1, -1);
    for (ll &x : a) cin >> x;
    pool = {};
    for (ll i = 0; i < n; i++) pool.push(&store[i]);

    SortedTree active;
    ll ans = 0, distinct = 0;
    for (ll i = 0; i < n; i++) {
        ll breed = a[i];
        if (last[breed] == -1) {
            ans += distinct;
            distinct++;
        } else {
            pll old = {last[breed], breed};
            ans += active.count_after(old);
            active.erase(old);
        }
        last[breed] = i;
        active.insert({i, breed});
    }

    cout << ans << '\n';

    return 0;
}
