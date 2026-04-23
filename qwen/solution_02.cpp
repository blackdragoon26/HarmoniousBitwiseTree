#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
const int H = 18;
const int MAX_MASK = 1 << H;

vector<int> adj[MAXN];
long long A[MAXN];
bool visited[MAXN];
int sz[MAXN];

int n;
long long ans = 0;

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

int get_centroid(int u, int parent, int total) {
    int root = u;
    dfs_size(u, parent, root, total);
    return root;
}

void dfs_collect(int u, int parent, int exclude, long long current_mask, map<int, int> &paths) {
    long long val = A[u];
    if ((current_mask & val) == 0) {
        long long new_mask = current_mask | val;
        paths[new_mask]++;
        for (int v : adj[u]) {
            if (v != parent && v != exclude && !visited[v]) {
                dfs_collect(v, u, exclude, new_mask, paths);
            }
        }
    }
    // If current_mask & val != 0, we don't extend nor include u
    // But what if u alone is valid? current_mask=0, val=val → 0&val==0 → so covered
}

// SOS array for fast subset sum
long long sos[MAX_MASK];

void build_sos(const unordered_map<int, long long>& freq) {
    fill(sos, sos + MAX_MASK, 0);
    for (auto [mask, cnt] : freq) {
        if (mask < MAX_MASK) {
            sos[mask] += cnt;
        }
    }
    for (int i = 0; i < H; i++) {
        for (int mask = 0; mask < MAX_MASK; mask++) {
            if (mask & (1 << i)) {
                sos[mask] += sos[mask ^ (1 << i)];
            }
        }
    }
}

void solve(int u) {
    int centroid = get_centroid(u, -1, n);
    visited[centroid] = true;

    vector<map<int, int>> all_paths;
    vector<int> children;

    for (int v : adj[centroid]) {
        if (!visited[v]) {
            map<int, int> paths;
            dfs_collect(v, centroid, centroid, 0, paths);
            if (!paths.empty()) {
                all_paths.push_back(paths);
                children.push_back(v);
            }
        }
    }

    // Sort by size for small-to-large
    vector<int> idx(all_paths.size());
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int i, int j) {
        return all_paths[i].size() < all_paths[j].size();
    });

    // Frequency map for masks from previous subtrees (path to child)
    unordered_map<int, long long> freq;
    const int THRESHOLD = 256;
    bool use_sos = false;

    for (int i : idx) {
        map<int, int>& local = all_paths[i];

        // Only consider paths that can attach to centroid
        vector<pair<int, int>> valid_local;
        for (auto [mask, cnt] : local) {
            if ((mask & A[centroid]) == 0) {
                valid_local.push_back({mask, cnt});
            }
        }

        // Query phase
        if (!use_sos && freq.size() < THRESHOLD) {
            long long sum_other = 0;
            for (auto [mask_v, cnt_v] : valid_local) {
                for (auto [mask_u, cnt_u] : freq) {
                    if ((mask_u & mask_v) == 0) {
                        ans += 1LL * cnt_u * cnt_v;
                    }
                }
            }
        } else {
            if (!use_sos) {
                build_sos(freq);
                use_sos = true;
            }
            for (auto [mask_v, cnt_v] : valid_local) {
                int comp = ((MAX_MASK - 1) ^ mask_v);
                ans += 1LL * cnt_v * sos[comp];
            }
        }

        // Insert phase: add to freq
        for (auto [mask_v, cnt_v] : valid_local) {
            freq[mask_v] += cnt_v;
            use_sos = false;  // mark stale
        }
    }

    // Rebuild SOS if needed, and add paths from nodes to centroid
    if (use_sos) {
        // Already built, but stale — rebuild if needed for query?
        // We don't query anymore
    } else {
        build_sos(freq);
        use_sos = true;
    }

    // Count paths from nodes to centroid: each valid path ending at child + A[c]
    for (auto [mask, cnt] : freq) {
        if ((mask & A[centroid]) == 0) {
            ans += cnt;
        }
    }

    // Recurse
    for (int v : children) {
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

    cout << ans << '\n';

    return 0;
}