#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
const int MAX_MASK = (1 << 18);  // 2^18 = 262144

vector<int> adj[MAXN];
int A[MAXN];
bool visited[MAXN];
int sz[MAXN];

int n;
long long ans = 0;

// DFS to get sizes
void dfs_size(int u, int parent, int &root, int total) {
    sz[u] = 1;
    int max_subtree = 0;
    for (int v : adj[u]) {
        if (v != parent && !visited[v]) {
            dfs_size(v, u, root, total);
            sz[u] += sz[v];
            if (sz[v] > max_subtree) {
                max_subtree = sz[v];
            }
        }
    }
    if (total - sz[u] > max_subtree) {
        root = u;
    }
}

// Collect all valid paths from current node to leaf in current component, without crossing visited
// Store: OR mask from node to just before centroid (not including centroid)
// Only add if the path is harmonious (no internal conflicts — ensured by propagation)
void dfs_collect(int u, int parent, int exclude, int current_mask, map<int, int> &paths) {
    // Check if current_mask is still valid: we assume only valid calls are made
    bool valid = true;
    // We are not including centroid
    int new_mask = current_mask;
    int val = A[u];

    // Can we add A[u]?
    if ((current_mask & val) != 0) {
        // Conflict within path
        // Do not extend, but we can still consider this node alone?
        // No — we are building from children to parent, but we should allow single node
        // We will not propagate, but this node itself might be valid
    } else {
        new_mask = current_mask | val;
        paths[new_mask]++;  // path from u to current point is valid
    }

    for (int v : adj[u]) {
        if (v != parent && v != exclude && !visited[v]) {
            if ((current_mask & val) == 0) {
                dfs_collect(v, u, exclude, new_mask, paths);
            }
            // else: no propagation
        }
    }

    // Also: the single node u is already added
}

// Get centroid
int get_centroid(int u, int parent, int total) {
    int root = u;
    dfs_size(u, parent, root, total);
    return root;
}

// Main solve: centroid decomposition
void solve(int u) {
    int centroid = get_centroid(u, -1, n);
    visited[centroid] = true;

    // Will collect contributions from different subtrees
    map<int, int> freq;

    // Traverse each subtree of the centroid
    for (int v : adj[centroid]) {
        if (visited[v]) continue;

        map<int, int> local_paths;
        dfs_collect(v, centroid, centroid, 0, local_paths);
        // Now process all pairs from this subtree and previous ones

        for (auto &[mask_v, cnt_v] : local_paths) {
            if ((mask_v & A[centroid]) != 0) continue; // cannot connect to centroid
            for (auto &[mask_u, cnt_u] : freq) {
                if ((mask_u & mask_v) == 0) {
                    ans += 1LL * cnt_u * cnt_v;
                }
            }
        }

        // Add valid ones to freq
        for (auto &[mask, cnt] : local_paths) {
            if ((mask & A[centroid]) == 0) {
                freq[mask] += cnt;
            }
        }
    }

    // Also count paths from centroid to other nodes (single side)
    for (auto &[mask, cnt] : freq) {
        // path from node to centroid (valid) => node to centroid is a valid path
        // So this gives 'cnt' valid paths from nodes to centroid
        ans += cnt;
    }
    // Note: centroid to itself is not counted (distinct nodes)

    // Recurse on subtrees
    for (int v : adj[centroid]) {
        if (!visited[v]) {
            solve(v);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
    }

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    ans = 0;
    solve(1);

    // Output answer
    cout << ans << '\n';

    return 0;
}