#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include"../doctest.h"
#include"solution.h"

int run(vector<int> nums){
    Solution s;
    return s.minimumAverageDifference(nums);
}

TEST_CASE("examples"){
    CHECK(run({2,5,3,9,5,3}) == 3);
    CHECK(run({0}) == 0);
}

TEST_CASE("edge"){
    CHECK(run({7}) == 0);               // 只有一個，右邊是空的 (平均算 0)
    CHECK(run({0,0,0}) == 0);           // 全部平手，取最小 index
    CHECK(run({4,2,0}) == 2);           // 答案在最後一個
    CHECK(run({1,0}) == 1);
    CHECK(run({0,1}) == 1);
    CHECK(run({1,2,3,4,5}) == 0);
    CHECK(run({5,4,3,2,1}) == 1);
    CHECK(run({3,3,3,3,10}) == 0);      // 平均要無條件捨去
    CHECK(run(vector<int>(100000, 100000)) == 0);  // 總和 1e10，int 會溢位
}
