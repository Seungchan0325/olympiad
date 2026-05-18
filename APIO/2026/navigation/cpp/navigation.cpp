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
    int mid = -1;
    int cnt = 0;
    for(int i = 0; i < N; i++) {
        if(find(P.begin(), P.end(), i) != P.end()) cnt++;
        if(cnt == 3) {
            mid = i;
            break;
        }
    }

    vector<int> sub(N);
    vector<int> T(N-1);
    auto dfs = [&](auto self, int u, int p, int dep) {
        if(find(P.begin(), P.end(), u) != P.end()) sub[u]++;
        for(auto v : g[u]) {
            if(v == p) continue;
            self(self, v, u, dep+1);
            sub[u] += sub[v];

            int u0 = min(v, u);
            int u1 = max(v, u);

        }
    };
}

std::vector<int> navigate(int K, int B, std::vector<int> C) {
    int i = C[0] % 3;
    int j = C[1] % 3;
    int a = C[0] / 3;
    int b = C[1] / 3;
    if(abs(i-j) == 1) {
        if(i < j) return {a, 6-a};
        else return {6-b, b};
    } else {
        if(i == 2) return {a, 6-a};
        else return {6-b, b};
    }
}
