#ifdef LOCAL
#include "grader.cpp"
#endif

#include "navigation.h"

#include <bits/stdc++.h>

using namespace std;

std::vector<int> construct_network(int N, int K, int B, std::vector<int> U,
                                   std::vector<int> V, std::vector<int> P) {
    vector<vector<int>> g(N);
    for(int i = 0; i < N-1; i++) {
        g[U[i]].push_back(V[i]);
        g[V[i]].push_back(U[i]);
    }
    int l = -1;
    int r = -1;
    int cnt = 0;
    for(int i = 0; i < N; i++) {
        if(find(P.begin(), P.end(), i) != P.end()) cnt++;
        if(cnt == 3 && l == -1) {
            l = i;
        }
        if(cnt == 4) {
            r = i;
            break;
        }
    }

    vector<int> T(N-1);
    for(int i = l; i < r; i++) {
        T[i] = 0;
    }

    vector<int> sub(N);
    auto dfs = [&](auto self, int u, int p, int dep) -> void {
        if(find(P.begin(), P.end(), u) != P.end()) sub[u]++;
        for(auto v : g[u]) {
            if(v == p) continue;
            self(self, v, u, dep+1);
            sub[u] += sub[v];

            int u0 = min(v, u);
            int u1 = max(v, u);
            int c = sub[v];
            int d = dep % 3;
            T[u0] = c * 3 + d;
        }
    };
    dfs(dfs, l, l+1, 0);
    dfs(dfs, r, r-1, 0);
    return T;
}

std::vector<int> navigate(int K, int B, std::vector<int> C) {
    if(C[0] == 0 && C[1] == 0) return {3, 3};
    int i = C[0] % 3;
    int j = C[1] % 3;
    int a = C[0] / 3;
    int b = C[1] / 3;
    if(abs(i-j) == 1) {
        if(i < j) return {6-a, a};
        else return {a, 6-a};
    } else {
        if(i == 2) return {6-a, a};
        else return {a, 6-a};
    }
}
