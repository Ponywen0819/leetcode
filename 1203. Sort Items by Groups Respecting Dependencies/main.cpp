#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include"../doctest.h"
#include"solution.h"
#include<algorithm>
#include<iostream>

// 答案不唯一：檢查是 0..n-1 的排列、before 都在前面、同組連續
bool valid(int n, const vector<int>& g, const vector<vector<int>>& b, const vector<int>& p){
    if((int)p.size() != n) return false;
    vector<int> pos(n, -1);
    for(int i=0;i<n;i++){
        if(p[i] < 0 || p[i] >= n || pos[p[i]] != -1) return false;
        pos[p[i]] = i;
    }
    for(int i=0;i<n;i++) for(int a: b[i]) if(pos[a] > pos[i]) return false;
    for(int i=1;i<n;i++)  // 同一組的 item 不能被別的組隔開
        if(g[p[i]] != -1 && g[p[i]] != g[p[i-1]])
            for(int j=0;j<i-1;j++) if(g[p[j]] == g[p[i]]) return false;
    return true;
}

// expect: 有沒有解
bool ok(int n, int m, vector<int> g, vector<vector<int>> b, bool expect){
    vector<int> g2 = g; vector<vector<int>> b2 = b;   // 你的解會改 group，傳副本
    Solution s;
    vector<int> r = s.sortItems(n, m, g2, b2);
    bool pass = expect ? valid(n, g, b, r) : r.empty();
    cout << (pass ? "OK   " : "FAIL ") << "n=" << n << " -> ";
    if(n > 20) cout << "[" << r.size() << " items]";
    else { cout << "["; for(size_t i=0;i<r.size();i++) cout << (i?",":"") << r[i]; cout << "]"; }
    cout << "\n";
    return pass;
}

TEST_CASE("examples"){
    CHECK(ok(8, 2, {-1,-1,1,0,0,1,0,-1}, {{},{6},{5},{6},{3,6},{},{},{}}, true));
    CHECK(ok(8, 2, {-1,-1,1,0,0,1,0,-1}, {{},{6},{5},{6},{3},{},{4},{}}, false));
}

TEST_CASE("edge"){
    CHECK(ok(1, 1, {-1}, {{}}, true));
    CHECK(ok(3, 1, {0,0,0}, {{},{},{}}, true));
    CHECK(ok(3, 1, {0,0,0}, {{1},{2},{}}, true));            // 組內要排 2,1,0
    CHECK(ok(3, 1, {-1,-1,-1}, {{1},{2},{}}, true));         // 全部沒組
    CHECK(ok(4, 2, {0,0,1,1}, {{2},{},{3},{}}, true));       // 組 1 要排在組 0 前面
    CHECK(ok(2, 1, {0,0}, {{1},{0}}, false));                // item 環
    CHECK(ok(3, 2, {0,1,0}, {{},{0},{1}}, false));           // item 沒環，但組會被拆開
    CHECK(ok(3, 1, {0,-1,0}, {{},{0},{1}}, false));          // 沒組的 item 夾在中間也不行
    CHECK(ok(4, 2, {0,0,1,1}, {{2},{},{1},{}}, false));      // 組環 0->1->0
}

TEST_CASE("big"){
    int n = 30000;
    vector<int> g(n, -1);
    vector<vector<int>> b(n);
    for(int i=0;i<n-1;i++) b[i].push_back(i+1);              // 一條長鏈，n-1 要第一個
    CHECK(ok(n, 1, g, b, true));
}
