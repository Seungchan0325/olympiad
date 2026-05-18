#ifdef LOCAL
#include "grader.cpp"
#endif

#include "bike.h"

#include <bits/stdc++.h>

using namespace std;

using ll = long long;

pair<vector<int>, vector<ll>> solve(int N, vector<int> A, vector<int> B)
{
    ll acc = 0;
    ll need = 0;
    vector<int> X;
    vector<ll> Y;
    vector<char> chk(N);
    for(int i = 0; i < N; i++) {
        X.push_back(i);
        if(A[i] > B[i]) {
            Y.push_back(B[i]-A[i]);
            acc += A[i]-B[i];
        } else {
            if(B[i]-A[i] <= acc) {
                Y.push_back(B[i]-A[i]);
                acc -= B[i]-A[i];
            } else {
                Y.push_back(0);
                chk[i] = true;
                need += B[i]-A[i];
            }
        }
        if(acc >= need && need > 0) {
            int j = i;
            while(need) {
                j--;
                X.push_back(j);
                if(chk[j]) {
                    Y.push_back(B[j]-A[j]);
                    acc -= B[j]-A[j];
                    need -= B[j]-A[j];
                } else {
                    Y.push_back(0);
                }
            }
            while(j < i) {
                j++;
                X.push_back(j);
                Y.push_back(0);
            }
        }
    }

    int l = 0;
    int r = ssize(Y)-1;
    while(Y[l] == 0) l++;
    while(Y[r] == 0) r--;
    return {vector<int>(X.begin()+l, X.begin()+r+1), vector<ll>(Y.begin()+l, Y.begin()+r+1)};
}

std::pair<std::vector<int>, std::vector<long long>>
        find_rebalancing_strategy(int N,
                                  std::vector<int> A,
                                  std::vector<int> B,
                                  std::vector<int> U,
                                  std::vector<int> V) {
    auto [x1, y1] = solve(N, A, B);
    reverse(A.begin(), A.end());
    reverse(B.begin(), B.end());
    auto [x2, y2] = solve(N, A, B);
    for(auto& i : x2) i = N-i-1;
    if(x1.size() < x2.size()) return {x1, y1};
    else return {x2, y2};
}
