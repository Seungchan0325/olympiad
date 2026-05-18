#ifdef LOCAL
#include "grader.cpp"
#endif

#include "permgame.h"
#include <bits/stdc++.h>

using namespace std;

int get_score(vector<int> p)
{
    int score = 0;
    for(int i = 0; i < p.size(); i++) {
        if(p[i] == i) score++;
    }
    return score;
}

vector<vector<int>> decomp(vector<int> p)
{
    int n = p.size();
    vector<char> vis(n);
    vector<vector<int>> res;
    for(int i = 0; i < n; i++) {
        if(vis[i]) continue;
        int j = i;
        vector<int> comp;
        while(!vis[j]) {
            comp.push_back(j);
            vis[j] = true;
            j = p[j];
        }
        if(comp.size() >= 2)
            res.push_back(comp);
    }
    return res;
}

vector<int> bfs(int s, int m, int e, vector<int> u, vector<int> v)
{
    vector<vector<int>> g(m);
    for(int i = 0; i < e; i++) {
        g[u[i]].push_back(v[i]);
        g[v[i]].push_back(u[i]);
    }
    vector<char> vst(m);
    vector<int> res;
    queue<int> q;
    q.push(s); vst[s] = true;
    while(q.size()) {
        int now = q.front(); q.pop();
        res.push_back(now);
        for(auto nxt : g[now]) {
            if(vst[nxt] || q.size() >= 1) continue;
            vst[nxt] = true;
            q.push(nxt);
        }
    }
    return res;
}

int Alice(int m, int e, vector<int> u, vector<int> v, int n, vector<int> p) {
    vector<int> deg(m);
    for(int i = 0; i < e; i++) deg[u[i]]++, deg[v[i]]++;
    for(int i = 0; i < m; i++) if(deg[i] > 2) return get_score(p);
    bool is_path = *min_element(deg.begin(), deg.end()) == 1;

    if(get_score(p) >= n-m+1) return get_score(p);

    vector<int> order;
    auto BobAct = [&](vector<int> t) {
        vector<int> tt(m);
        for(int i = 0; i < m; i++) tt[order[i]] = t[i];
        int i = Bob(tt);
        swap(p[tt[u[i]]], p[tt[v[i]]]);
    };

    if(is_path) {
        auto s = min_element(deg.begin(), deg.end()) - deg.begin();
        order = bfs(s, m, e, u, v);
    } else {
        order = bfs(0, m, e, u, v);
    }

    if(is_path && m == 2) {
        while(true) {
            auto cycs = decomp(p);
            vector<int> t;
            for(auto c : cycs) t.insert(t.end(), c.begin(), c.end());
            if(t.size() >= m) BobAct(t);
            else break;
        }
        return n;
    }

    if(is_path || (m%2 == 0 && get_score(p) == n-m)) {
        while(true) {
            auto cycs = decomp(p);
            vector<int> t;
            for(auto c : cycs) t.insert(t.end(), c.begin(), c.end());
            if(t.size() >= m) BobAct(t);
            else break;
        }
        return n-m+1;
    } else {
        if(m%2 == 0) {
            while(true) {
                auto cycs = decomp(p);
                bool done = true;
                vector<vector<int>> remains;
                for(auto c : cycs) {
                    if(c.size() == m) {
                        done = false;
                        BobAct(c);
                    }
                    else if(c.size() > m+1) {
                        int s = c.size();
                        vector<int> t;
                        int cur = 0;
                        t.push_back(c[cur]);
                        for(int i = 0; i < m/2-1; i++) {
                            if(cur % (2*(s-m)-2) == 0) cur += s-m;
                            else cur++;
                            t.push_back(c[cur]);
                        }
                        cur++;
                        t.push_back(c[cur]);

                        cur -= s-m;
                        t.push_back(c[cur]);
                        for(int i = 0; i < m/2-2; i++) {
                            if(cur % (2*(s-m)-2) == 1) cur -= s-m;
                            else cur--;
                            t.push_back(c[cur]);
                        }
                        done = false;
                        BobAct(t);
                    } else {
                        remains.push_back(c);
                    }
                }
                vector<int> t;
                for(auto c : remains) {
                    int s = min<int>(c.size(), m-1);
                    t.insert(t.end(), c.begin(), c.begin()+s);
                }
                if(t.size() >= m) {
                    done = false;
                    BobAct(t);
                }
                if(done) break;
            }
            return n-m-1;
        } else {
            while(true) {
                auto cycs = decomp(p);
                bool done = true;
                vector<vector<int>> odd, even;
                for(auto c : cycs) {
                    if(c.size() == m) {
                        done = false;
                        BobAct(c);
                    }
                    else if(c.size() > m && c.size()%2 == 1) {
                        done = false;
                        swap(c[m-1], c[m]);
                        BobAct(c);
                    }
                    else if(c.size()%2 == 0) even.push_back(c);
                    else odd.push_back(c);
                }
                if(odd.size()) {
                    vector<int> t;
                    t.insert(t.end(), odd[0].begin(), odd[0].end());
                    for(int i = 0; i < even.size() && t.size() < m; i++)
                        t.insert(t.end(), even[i].begin(), even[i].end());
                    for(int i = 1; i+1 < odd.size() && t.size() < m; i++) {
                        t.push_back(odd[i][0]);
                        t.push_back(odd[i+1][0]);
                        t.insert(t.end(), odd[i].begin()+1, odd[i].end());
                        t.insert(t.end(), odd[i+1].begin()+1, odd[i+1].end());
                    }
                    if(t.size() >= m) {
                        done = false;
                        BobAct(t);
                    }
                }
                if(done) break;
            }
        }
    }
    return get_score(p);
}
