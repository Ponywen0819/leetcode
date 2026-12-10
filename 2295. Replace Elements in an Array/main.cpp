#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include"../doctest.h"
#include"solution.h"

vector<int> run(vector<int> nums, vector<vector<int>> ops){
    Solution s;
    return s.arrayChange(nums, ops);
}

TEST_CASE("examples"){
    CHECK(run({1,2,4,6}, {{1,3},{4,7},{6,1}}) == vector<int>{3,2,7,1});
    CHECK(run({1,2}, {{1,3},{2,1},{3,2}}) == vector<int>{2,1});
}

TEST_CASE("edge"){
    CHECK(run({5}, {}) == vector<int>{5});                              // 沒有操作
    CHECK(run({5}, {{5,6},{6,7},{7,5}}) == vector<int>{5});             // 同一格連續換，最後換回原值
    CHECK(run({1,2,3}, {{1,4},{2,1},{4,2}}) == vector<int>{2,1,3});     // 換掉的值被別格拿去用
    CHECK(run({1,2,3}, {{3,1000000}}) == vector<int>{1,2,1000000});    // 值到 1e6
    CHECK(run({10,20}, {{10,30},{30,40},{40,10}}) == vector<int>{10,20});
}

TEST_CASE("big"){   // n = m = 1e5，暴力 index 查找 O(nm) 會超時
    int n = 100000;
    vector<int> nums(n), expect(n);
    vector<vector<int>> ops;
    for(int i=0;i<n;i++){ nums[i] = i+1; expect[i] = i+1+n; }
    for(int i=n-1;i>=0;i--) ops.push_back({i+1, i+1+n});   // 從尾巴換，線性搜尋最慢
    CHECK((run(nums, ops) == expect));                     // 雙括號避免印出 10 萬筆
}
