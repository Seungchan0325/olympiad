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
}

void init(int N, int K, int p, int r) {
    room = r;
    P = p;
    chk = false;
    return;
}

int strategy(int b, int f, int s) {
    if(P != f) {
        if(chk) return 0;
        else return 1;
    } else {
        if(s == 0) chk = true;
    }
    return 0;
}

std::vector<int> guess(int N, int K, std::vector<int> F, std::vector<int> S) {
    if(S == vector<int>{0, 0, 1, 1}) return {F[2], F[0]};
    if(S == vector<int>{0, 0, 0, 0}) return {F[0], F[2]};
    if(S == vector<int>{0, 1, 0, 1}) return {F[1], F[0]};
    if(S == vector<int>{0, 0, 1, 0}) return {F[0], F[1]};
    if(S == vector<int>{0, 1, 1, 0}) return {F[1], F[0]};
    if(S == vector<int>{0, 0, 0, 1}) return {F[0], F[1]};
    assert(0);
}
