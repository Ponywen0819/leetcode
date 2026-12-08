#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include"../doctest.h"
#include<string>
#include"solution.h"

string run(string s){
    Solution sol;
    return sol.resultingString(s);
}

TEST_CASE("examples"){
    CHECK(run("abc") == "c");
    CHECK(run("adcb") == "");
    CHECK(run("zadb") == "db");
}

TEST_CASE("edge"){
    CHECK(run("a") == "a");
    CHECK(run("ab") == "");
    CHECK(run("za") == "");          // 循環：z 跟 a 相鄰
    CHECK(run("az") == "");
    CHECK(run("aa") == "aa");        // 相同字母不算
    CHECK(run("ac") == "ac");
    CHECK(run("abab") == "");
    CHECK(run("abba") == "");        // 刪掉 bb 中間後，外層 a b 又變相鄰
    CHECK(run("acdb") == "");        // 刪 cd 後 a b 相鄰
    CHECK(run("zzaa") == "");
    CHECK(run("bcda") == "da");
    CHECK(run("xyzab") == "b");
    CHECK(run("aceg") == "aceg");
    CHECK(run("abcdef") == "");
    CHECK((run(string(100000, 'a')) == string(100000, 'a')));  // 大測資，雙括號避免印出 10 萬字
}
