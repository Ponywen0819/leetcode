#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include"../doctest.h"
#include<string>
#include"solution.h"

bool run(string s, string sub, vector<vector<char>> mp){
    Solution sol;
    return sol.matchReplacement(s, sub, mp);
}

TEST_CASE("examples"){
    CHECK(run("fool3e7bar", "leet", {{'e','3'},{'t','7'},{'t','8'}}) == true);
    CHECK(run("fooleetbar", "f00l", {{'o','0'}}) == false);
    CHECK(run("Fool33tbaR", "leetd", {{'e','3'},{'t','7'},{'t','8'},{'d','b'},{'p','b'}}) == true);
}

TEST_CASE("edge"){
    CHECK(run("abc", "abc", {}) == true);                     // 不用換
    CHECK(run("a", "b", {}) == false);
    CHECK(run("a", "b", {{'b','a'}}) == true);
    CHECK(run("b", "a", {{'b','a'}}) == false);               // 只能 sub 的 old -> new，方向反了
    CHECK(run("c", "a", {{'a','b'},{'b','c'}}) == false);     // 不能連鎖換 a->b->c
    CHECK(run("xy", "aa", {{'a','x'},{'a','y'}}) == true);    // 同一個字母不同位置可以換成不同的
    CHECK(run("zzzab", "ab", {}) == true);                    // 在最後面
    CHECK(run("ab", "abc", {}) == false);                     // sub 比 s 長
    CHECK(run("1A", "aA", {{'a','1'}}) == true);              // 數字 / 大寫
    CHECK(run("A", "a", {}) == false);                        // 大小寫不同
    CHECK(run("aaab", "aab", {}) == true);                    // 第一個位置失敗要從下一個重來
}

TEST_CASE("big"){
    string s = string(4999, 'a') + "b";
    CHECK(run(s, string(999, 'a') + "b", {}) == true);
    CHECK(run(s, string(999, 'a') + "c", {}) == false);
}
