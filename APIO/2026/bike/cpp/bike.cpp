#ifdef LOCAL
#include "grader.cpp"
#endif

#include "bike.h"

#include <bits/stdc++.h>

using namespace std;

using ll = long long;

std::pair<std::vector<int>, std::vector<long long>>
        find_rebalancing_strategy(int N,
                                  std::vector<int> A,
                                  std::vector<int> B,
                                  std::vector<int> U,
                                  std::vector<int> V) {

    vector<vector<int>> g(N);
    for(int i = 0; i < U.size(); i++) {
        g[U[i]].push_back(V[i]);
        g[V[i]].push_back(U[i]);
    }

    int rt = -1;
    for(int i = 0; i < N; i++) {
        if(A[i] > 0) {
            rt = i;
            break;
        }
    }

    vector<int> cnt(N), dep(N);
    auto dfs = [&](auto self, int u, int p) -> void{
        cnt[u] = B[u];
        for(auto v : g[u]) {
            if(v == p) continue;
            self(self, v, u);
            cnt[u] += cnt[v];
            if(cnt[v]) dep[u] = max(dep[u], dep[v]+1);
        }
        sort(g[u].begin(), g[u].end(), [&](int v, int w){
            return dep[v] < dep[w];
        });
    };
    dfs(dfs, rt, -1);

    vector<int> X;
    vector<ll> Y;
    auto dfs2 = [&](auto self, int u, int p) -> void {
        X.push_back(u);
        Y.push_back(B[u] - A[u]);
        cnt[u] = B[u];
        for(auto v : g[u]) {
            if(v == p || cnt[v] == 0) continue;
            self(self, v, u);
            X.push_back(u);
            Y.push_back(0);
        }
    };
    dfs2(dfs2, rt, -1);

    while(true) {
        if(Y.empty()) break;
        if(Y.back()) break;
        Y.pop_back();
        X.pop_back();
    }

    return {X, Y};
}
