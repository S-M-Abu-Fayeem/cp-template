
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAX_N = 200005;

int n;
vector<int> adj[MAX_N];

// downDP[u] = DP contribution from u's subtree
// answer[u] = answer when the tree is rooted at u
ll downDP[MAX_N], answer[MAX_N];

// Merge two DP states.
// Must be associative.
ll mergeDP(ll a, ll b) {
    return max(a, b); // Change according to problem
}

// Convert a neighbor's DP into its contribution to u.
ll addRoot(ll childDP) {
    return childDP + 1; // Change according to problem
}

// Bottom-up DFS.
void dfsDown(int u, int parent) {
    downDP[u] = 0; // Identity element for mergeDP

    for (int v : adj[u]) {
        if (v == parent) continue;

        dfsDown(v, u);

        ll childContribution = addRoot(downDP[v]);
        downDP[u] = mergeDP(downDP[u], childContribution);
    }
}

// Top-down DFS using prefix and suffix.
void dfsReroot(int u, int parent, ll parentContribution) {

    int degree = adj[u].size();

    vector<ll> contribution(degree);
    vector<ll> prefix(degree + 1);
    vector<ll> suffix(degree + 1);

    // Collect contribution from every neighbor.
    for (int i = 0; i < degree; i++) {
        int v = adj[u][i];

        if (v == parent) {
            contribution[i] = parentContribution;
        } else {
            contribution[i] = addRoot(downDP[v]);
        }
    }

    // Prefix merge.
    prefix[0] = 0; // Identity element

    for (int i = 0; i < degree; i++) {
        prefix[i + 1] = mergeDP(prefix[i], contribution[i]);
    }

    // Suffix merge.
    suffix[degree] = 0; // Identity element

    for (int i = degree - 1; i >= 0; i--) {
        suffix[i] = mergeDP(contribution[i], suffix[i + 1]);
    }

    // Full DP when rooted at u.
    answer[u] = prefix[degree];

    // Reroot into each child.
    for (int i = 0; i < degree; i++) {
        int v = adj[u][i];

        if (v == parent) continue;

        // Merge all contributions except v's.
        ll contributionWithoutV = mergeDP(
            prefix[i],
            suffix[i + 1]
        );

        // Convert u's remaining contribution into u -> v.
        ll newParentContribution = addRoot(contributionWithoutV);

        dfsReroot(v, u, newParentContribution);
    }
}

void solve() {
    cin >> n;

    for (int u = 1; u <= n; u++) {
        adj[u].clear();
        downDP[u] = answer[u] = 0;
    }

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dfsDown(1, 0);
    dfsReroot(1, 0, 0);

    for (int u = 1; u <= n; u++) {
        cout << answer[u] << " \n"[u == n];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
