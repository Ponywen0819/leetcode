#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include"../doctest.h"
#include"solution.h"

long long run(vector<int> nums){
    Solution s;
    return s.subArrayRanges(nums);
}

TEST_CASE("examples"){
    CHECK(run({1,2,3}) == 4);
    CHECK(run({1,3,3}) == 4);
    CHECK(run({4,-2,-3,4,1}) == 59);
}

TEST_CASE("edge"){
    CHECK(run({5}) == 0);
    CHECK(run({7,7,7}) == 0);                         // 全相同
    CHECK(run({1,2}) == 1);
    CHECK(run({3,1,2}) == 5);
    CHECK(run({2,1,3,1,2}) == 18);                    // 重複值，單調棧要處理相等
    CHECK(run({-1000000000,1000000000}) == 2000000000LL);  // 單一個差就超過 int
}

TEST_CASE("big"){   // n = 1000
    vector<int> alt(1000), inc(1000);
    for(int i=0;i<1000;i++){ alt[i] = i%2 ? -1000000000 : 1000000000; inc[i] = i+1; }
    CHECK(run(alt) == 999000000000000LL);             // 總和 ~1e15，要 long long
    CHECK(run(inc) == 166666500LL);
}
