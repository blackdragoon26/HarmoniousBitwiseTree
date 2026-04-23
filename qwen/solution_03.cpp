#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

vector<int> adj[MAXN];
long long A[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;

    bool all_zero = true;
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
        if (A[i] != 0) all_zero = false;
    }

    for (int i = 0; i < n-1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    if (all_zero) {
        // Every path is harmonious
        long long ans = 1LL * n * (n - 1) / 2;
        cout << ans << '\n';
        return 0;
    }

    // Otherwise, bounded DFS with pruning
    // But might still be slow on many zeros
    // We try to use the fact that non-zeros are rare or pruning is strong

    long long ans = 0;

    for (int start = 1; start <= n; start++) {
        // DFS from start, only move forward if label > start to ensure no double counting? No, we use (start, current) with start < current
        // But we allow current < start? we only count if current > start
        // Stack: (node, parent, OR_mask)
        stack<tuple<int, int, long long>> st;
        st.push({start, -1, A[start]});
        while (!st.empty()) {
            auto [u, parent, or_mask] = st.top();
            st.pop();

            // This path is start -> u
            if (u > start) {
                ans++;
            }

            for (int v : adj[u]) {
                if (v == parent) continue;
                if (A[v] & or_mask) continue;  // would cause duplicate bit
                st.push({v, u, or_mask | A[v]});
            }
        }
    }

    cout << ans << '\n';
    return 0;
}