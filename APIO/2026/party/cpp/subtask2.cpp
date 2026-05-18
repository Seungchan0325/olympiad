#ifdef LOCAL
#include "grader.cpp"
#endif

#include "party.h"

#include <bits/stdc++.h>

using namespace std;

namespace {
    int room = 0;
    int P = 0;
    bool chk = false;
    int c = -1;
    int cnt = 0;
}

void init(int N, int K, int p, int r) {
    room = r;
    P = p;
    chk = false;
    c = -1;
    cnt = 0;
    return;
}

int strategy(int b, int f, int s) {
    if(P == room) return 0;
    if(f == room && cnt <= P) {
        cnt++;
        return 1;
    }
    return 0;
}

std::vector<int> guess(int N, int K, std::vector<int> F, std::vector<int> S) {
    vector<int> cnt(N);
    for(int i = 0; i < N*N; i++) {
        cnt[F[i]] += (S[i] == 0);
    }

    vector<int> P(N);
    for(int i = 0; i < N; i++) {
        if(cnt[i] == 0) P[i] = i;
        else P[i] = cnt[i]-1;
    }
    return P;
}
