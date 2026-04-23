// #pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;

const int MAXV = 1 << 18;   // 262144

int N;
vector<int> A;
vector<vector<int>> adj;
vector<bool> decomposed;
vector<int> sz;

long long global_freq[MAXV];
long long local_freq[MAXV];

void dfs_sz(int u, int p) {
    sz[u] = 1;
    for (int v : adj[u]) {
        if (v != p && !decomposed[v]) {
            dfs_sz(v, u);
            sz[u] += sz[v];
        }
    }
}

int find_centroid(int u, int p, int total) {
    for (int v : adj[u]) {
        if (v != p && !decomposed[v] && sz[v] > total / 2) {
            return find_centroid(v, u, total);
        }
    }
    return u;
}

void collect_masks(int u, int p, int cur_mask, vector<int>& out) {
    if ((cur_mask & A[u]) != 0) return;
    int new_mask = cur_mask | A[u];
    out.push_back(new_mask);
    for (int v : adj[u]) {
        if (v != p && !decomposed[v]) {
            collect_masks(v, u, new_mask, out);
        }
    }
}

void sos_dp(long long* F) {
    for (int i = 0; i < 18; ++i) {
        for (int mask = 0; mask < MAXV; ++mask) {
            if (mask & (1 << i)) {
                F[mask] += F[mask ^ (1 << i)];
            }
        }
    }
}

long long solve_centroid(int entry) {
    dfs_sz(entry, -1);
    int C = find_centroid(entry, -1, sz[entry]);

    // We will count paths that pass through C.
    long long ans = 0;

    // Global frequency array for masks from previously processed children.
    memset(global_freq, 0, sizeof(global_freq));

    // Process each child subtree of C.
    for (int v : adj[C]) {
        if (decomposed[v]) continue;

        vector<int> child_masks;
        collect_masks(v, C, 0, child_masks);

        // Filter masks that are disjoint with A[C] itself.
        vector<int> valid;
        for (int m : child_masks) {
            if ((m & A[C]) == 0) {
                valid.push_back(m);
            }
        }

        // Count pairs with previously seen masks from other children.
        // First, compute SOS DP on global_freq (must be up-to-date).
        memcpy(local_freq, global_freq, sizeof(global_freq));
        sos_dp(local_freq);

        for (int m : valid) {
            int complement = (~m) & (MAXV - 1);
            ans += local_freq[complement];
        }

        // Add current child's masks to global_freq.
        for (int m : valid) {
            global_freq[m]++;
        }
    }

    // Count single‑node path anchored at C? The problem asks for unordered pairs of distinct nodes,
    // so we only count paths with length >= 1 (i.e., at least one edge). But paths that are just C
    // with a descendant are counted above because we consider pairs (mask, empty) – but we didn't add
    // empty mask. We must also count paths that consist of C + one descendant. Those are valid if
    // A[C] & descendant_mask == 0. We can simply count all valid masks from children individually.
    // Let's add them now.
    for (int v : adj[C]) {
        if (decomposed[v]) continue;
        vector<int> child_masks;
        collect_masks(v, C, 0, child_masks);
        for (int m : child_masks) {
            if ((m & A[C]) == 0) ans++;
        }
    }

    // Mark centroid as decomposed and recurse.
    decomposed[C] = true;
    for (int v : adj[C]) {
        if (!decomposed[v]) {
            ans += solve_centroid(v);
        }
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N;
    A.resize(N + 1);
    for (int i = 1; i <= N; ++i) cin >> A[i];
    adj.resize(N + 1);
    for (int i = 0; i < N - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    decomposed.assign(N + 1, false);
    sz.resize(N + 1);

    long long result = solve_centroid(1);
    cout << result << '\n';

    return 0;
} 
