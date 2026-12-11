#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include"../doctest.h"
#include<string>
#include<algorithm>
#include"solution.h"

string run(string s, vector<vector<int>> pairs){
    Solution sol;
    return sol.smallestStringWithSwaps(s, pairs);
}

TEST_CASE("examples"){
    CHECK(run("dcab", {{0,3},{1,2}}) == "bacd");
    CHECK(run("dcab", {{0,3},{1,2},{0,2}}) == "abcd");
    CHECK(run("cba", {{0,1},{1,2}}) == "abc");
}

TEST_CASE("edge"){
    CHECK(run("a", {}) == "a");
    CHECK(run("ba", {}) == "ba");                         // 沒有 pair，不能動
    CHECK(run("ba", {{0,0}}) == "ba");                    // 自己跟自己
    CHECK(run("ba", {{1,0}}) == "ab");                    // pair 順序反過來
    CHECK(run("dcba", {{0,1},{0,1}}) == "cdba");          // 重複的 pair
    CHECK(run("zyxwv", {{0,4},{4,2}}) == "vyxwz");        // 0,2,4 連通，1,3 不動
    CHECK(run("edcba", {{0,2},{2,4},{1,3}}) == "abcde");  // 兩個分開的群組
    CHECK(run("bbaa", {{0,3}}) == "abab");                // 重複字母
}

TEST_CASE("big"){   // n = 1e5 一條長鏈，全部連通 -> 整串排序
    int n = 100000;
    string s(n, 'a');
    for(int i=0;i<n;i++) s[i] = 'z' - i % 26;
    vector<vector<int>> pairs;
    for(int i=0;i+1<n;i++) pairs.push_back({i, i+1});
    string expect = s;
    sort(expect.begin(), expect.end());
    CHECK((run(s, pairs) == expect));   // 雙括號避免印出 10 萬字
}
