
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAX_N = 200005;

int n, timer;
vector<int> adj[MAX_N];

// First and second occurrence of each node.
int tin[MAX_N], tout[MAX_N];

// Double Euler Tour: every node appears twice.
int euler[2 * MAX_N];

// Subtree information.
int subtreeSize[MAX_N];

// --------------------------------------------------
// Double Euler Tour DFS
// --------------------------------------------------

void dfs(int u, int parent) {

    // Entry event: record u when entering.
    tin[u] = ++timer;
    euler[timer] = u;

    subtreeSize[u] = 1;

    for (int v : adj[u]) {
        if (v == parent) continue;

        dfs(v, u);

        subtreeSize[u] += subtreeSize[v];
    }

    // Exit event: record u when leaving.
    tout[u] = ++timer;
    euler[timer] = u;
}

// --------------------------------------------------
// Tree Queries
// --------------------------------------------------

// Check whether v belongs to the subtree of u.
bool isInSubtree(int u, int v) {
    return tin[u] <= tin[v] && tin[v] <= tout[u];
}

// Check whether u is an ancestor of v (including itself).
bool isAncestor(int u, int v) {
    return tin[u] <= tin[v] && tout[v] <= tout[u];
}

// Get subtree size.
int getSubtreeSize(int u) {
    return subtreeSize[u];
}

// --------------------------------------------------
// Fenwick Tree (Binary Indexed Tree)
// --------------------------------------------------

struct FenwickTree {

    int size;
    vector<ll> bit;

    FenwickTree(int n = 0) {
        init(n);
    }

    void init(int n) {
        size = n;
        bit.assign(n + 1, 0);
    }

    // Add value at position idx.
    void update(int idx, ll value) {
        for (; idx <= size; idx += idx & -idx) {
            bit[idx] += value;
        }
    }

    // Prefix sum [1, idx].
    ll query(int idx) {
        ll sum = 0;

        for (; idx > 0; idx -= idx & -idx) {
            sum += bit[idx];
        }

        return sum;
    }

    // Range sum [l, r].
    ll query(int l, int r) {
        return query(r) - query(l - 1);
    }
};

// --------------------------------------------------
// Root-to-Node Path Queries
// --------------------------------------------------

// Add value to node u's root-to-node path.
// Uses entry +value and exit -value.
void updateRootPath(FenwickTree &bit, int u, ll value) {
    bit.update(tin[u], value);
    bit.update(tout[u], -value);
}

// Get accumulated updates on root-to-node path.
ll queryRootPath(FenwickTree &bit, int u) {
    return bit.query(tin[u]);
}

// --------------------------------------------------
// Solve
// --------------------------------------------------

void solve() {

    cin >> n;

    for (int u = 1; u <= n; u++) {
        adj[u].clear();
    }

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Reset DFS state.
    timer = 0;

    // Build double Euler Tour.
    dfs(1, 0);

    // Initialize Fenwick Tree.
    FenwickTree bit(2 * n);

    // Example: add 5 to root-to-node path of node 4.
    // updateRootPath(bit, 4, 5);

    // Example: query accumulated updates on path 1 -> 4.
    // cout << queryRootPath(bit, 4) << '\n';

    // Example: check ancestor relationship.
    // cout << isAncestor(2, 4) << '\n';

    // Print Euler Tour.
    for (int i = 1; i <= timer; i++) {
        cout << euler[i] << " ";
    }

    cout << '\n';
}

int main() {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
