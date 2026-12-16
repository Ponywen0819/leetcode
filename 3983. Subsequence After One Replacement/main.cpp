#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include"../doctest.h"
#include<string>
#include"solution.h"

bool run(string s, string t){
    Solution sol;
    return sol.canMakeSubsequence(s, t);
}

TEST_CASE("examples"){
    CHECK(run("cat", "chat") == true);
    CHECK(run("plane", "apple") == false);
}

TEST_CASE("edge"){
    CHECK(run("a", "b") == true);         // 換掉唯一一個
    CHECK(run("ab", "a") == false);       // s 比 t 長
    CHECK(run("ab", "ab") == true);       // 不用換
    CHECK(run("xb", "ab") == true);       // 換第一個
    CHECK(run("ax", "ab") == true);       // 換最後一個
    CHECK(run("abc", "axc") == true);     // 換中間
    CHECK(run("ace", "abcde") == true);   // 本來就是子序列
    CHECK(run("abc", "xyc") == false);    // 要換兩個
    CHECK(run("abc", "xyz") == false);
    CHECK(run("zzz", "abc") == false);
    CHECK(run("xx", "ab") == false);
    CHECK(run("aba", "aab") == false);    // 順序不
    CHECK(run("aba", "baa") == false);    // 順序不對對
    CHECK(run("abcd", "abd") == false);
    CHECK(run("xax", "abab") == false);   // 頭尾都要換
    CHECK(run("bab", "aab") == true);     // 換 s[0]
}

TEST_CASE("big"){
    string t(100000, 'a');
    CHECK(run(string(100000, 'a'), t) == true);
    CHECK(run(string(99999, 'a') + "b", t) == true);
    CHECK(run("b" + string(99998, 'a') + "b", t) == false);
    CHECK(run(string(50000, 'a') + "b" + string(49999, 'a'), t) == true);
}
