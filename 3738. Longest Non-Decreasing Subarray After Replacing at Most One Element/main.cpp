#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include"../doctest.h"
#include"solution.h"

int run(vector<int> nums){
    Solution s;
    return s.longestSubarray(nums);
}

TEST_CASE("examples"){
    CHECK(run({1,2,3,1,2}) == 4);
    CHECK(run({2,2,2,2,2}) == 5);
}

TEST_CASE("edge"){
    CHECK(run({5}) == 1);
    CHECK(run({2,1}) == 2);                  // 換任一個都行
    CHECK(run({3,2,1}) == 2);
    CHECK(run({5,4,3,2,1}) == 2);            // 全遞減
    CHECK(run({1,5,2,3}) == 4);              // 換中間凸起的 5
    CHECK(run({1,2,10,3,4}) == 5);           // 換 10 接起左右兩段
    CHECK(run({1,3,2,2}) == 4);              // 3 換成 1~2
    CHECK(run({4,5,1,2,3}) == 4);            // 接不起來：換 5 或 1 只能延長一段
    CHECK(run({1,2,3,0,4,5}) == 6);          // 換掉低谷 0
    CHECK(run({1,2,5,3,3,1,4}) == 5);
    CHECK(run({3,1,2,1,2}) == 4);
    CHECK(run({10,1,10,1}) == 3);
}

TEST_CASE("big"){
    int n = 100000;
    vector<int> dec(n), inc(n);
    for(int i=0;i<n;i++){ dec[i] = n - i; inc[i] = i + 1; }
    inc[n/2] = 1;                            // 中間挖一個洞，換回來就整條
    CHECK(run(dec) == 2);
    CHECK(run(inc) == n);
}
