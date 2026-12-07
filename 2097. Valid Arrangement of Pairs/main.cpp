#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include"../doctest.h"
#include"solution.h"
#include<algorithm>
#include<iostream>

void print(const vector<vector<int>>& v){
    if(v.size() > 20){ cout << "[" << v.size() << " pairs]"; return; } // ponytail: 長鏈只印長度
    cout << "[";
    for(size_t i = 0;i<v.size();i++) cout << (i ? "," : "") << "[" << v[i][0] << "," << v[i][1] << "]";
    cout << "]";
}

// 答案不唯一，所以檢查：用的 pair 跟輸入一樣 + 頭尾相接
bool valid(vector<vector<int>> pairs, vector<vector<int>> ans){
    for(size_t i = 1;i<ans.size();i++)
        if(ans[i-1][1] != ans[i][0]) return false;
    sort(pairs.begin(), pairs.end());
    sort(ans.begin(), ans.end());
    return pairs == ans;
}

bool ok(vector<vector<int>> pairs){
    Solution s;
    vector<vector<int>> in = pairs;
    vector<vector<int>> out = s.validArrangement(in);
    bool res = valid(pairs, out);
    cout << (res ? "OK   " : "FAIL ");
    print(pairs); cout << " -> "; print(out); cout << "\n";
    return res;
}

TEST_CASE("examples"){
    CHECK(ok({{5,1},{4,5},{11,9},{9,4}}));
    CHECK(ok({{1,3},{3,2},{2,1}}));
    CHECK(ok({{1,2},{1,3},{2,1}}));
}

TEST_CASE("edge"){
    CHECK(ok({{7,8}}));                          // 只有一個 pair
    CHECK(ok({{2,3},{1,2}}));                    // 起點不是 pairs[0]
    CHECK(ok({{1,3},{1,2},{2,1}}));              // 先走 1->3 會卡死
    CHECK(ok({{1,2},{2,3},{3,1},{1,4},{4,1}}));  // 兩個環接在 1
    CHECK(ok({{0,1000000000},{1000000000,0}}));  // 大數值
    CHECK(ok({{0,8},{11,20},{4,15},{18,17},{17,4},{6,14},{15,0},{13,3},{14,9},{19,13},{3,11},{2,19},{20,2},{9,19},{8,6}}));

    vector<vector<int>> chain;               // 長鏈，打亂順序
    for(int i = 0;i<1000;i++) chain.push_back({i, i+1});
    reverse(chain.begin(), chain.end());
    CHECK(ok(chain));
}
