#include <bits/stdc++.h>
using namespace std;

int N;
vector<int> A;
vector<vector<int>> adj;
long long ans = 0;

void dfs(int start, int u, int p, long long sum, long long xr) {
    if (start < u && sum == xr) {
        ans++;
    }
    for (int v : adj[u]) {
        if (v != p) {
            dfs(start, v, u, sum + A[v], xr ^ A[v]);
        }
    }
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
    for (int i = 1; i <= N; ++i) {
        dfs(i, i, -1, A[i], A[i]);
    }
    cout << ans << '\n';
    return 0;
}
