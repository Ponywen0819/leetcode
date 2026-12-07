#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include"../doctest.h"
#include<string>
#include"solution.h"

TEST_CASE("examples"){
    Solution s;
    CHECK(s.minimumBuckets("H..H") == 2);
    CHECK(s.minimumBuckets(".H.H.") == 1);
    CHECK(s.minimumBuckets(".HHH.") == -1);
}

TEST_CASE("edge"){
    Solution s;
    CHECK(s.minimumBuckets("H") == -1);       // 只有一隻，旁邊沒位置
    CHECK(s.minimumBuckets(".") == 0);        // 沒有倉鼠
    CHECK(s.minimumBuckets(".....") == 0);
    CHECK(s.minimumBuckets(".H") == 1);       // 只能放左邊
    CHECK(s.minimumBuckets("H.") == 1);       // 只能放右邊
    CHECK(s.minimumBuckets("HH") == -1);
    CHECK(s.minimumBuckets("H.H") == 1);      // 一桶餵兩隻
    CHECK(s.minimumBuckets("H.H.H") == 2);
    CHECK(s.minimumBuckets(".HH.") == 2);     // 兩隻相鄰，各放外側
    CHECK(s.minimumBuckets("H.HH.") == 2);
    CHECK(s.minimumBuckets("HH.HH") == -1);   // 頭尾的 H 只鄰 H
}
