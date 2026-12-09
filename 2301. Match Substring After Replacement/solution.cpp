#include"solution.h"
#include<iostream>
#include<unordered_map>
#include<queue>
using namespace std;

bool Solution::matchReplacement(string s, string sub, vector<vector<char>>& mappings)
{
    vector<vector<string>> grid;
    unordered_map<char,vector<char>> quick_map;
    for(auto& e:mappings)
    {
        quick_map[e[0]].push_back(e[1]);
    }

    int max = s.size() - sub.size();
    int index = 0;
    while (index <= max)
    {
        int match_sub = 1;
        for(int sub_i = 0;sub_i< sub.size();sub_i++)
        {
            char& current_sub = sub[sub_i];
            char& current_s = s[index+sub_i];
            if(current_sub == current_s) continue;
            auto map_res = quick_map.find(current_sub);
            if(map_res == quick_map.end()){  match_sub=-1; break; }

            vector<char>& replace = map_res->second;
            int match = -1;
            for(auto &c:replace)
            {
                if(c == current_s) { match =1; break;}
            }

            if(match == -1) { match_sub=-1; break;}
        }
        if(match_sub == 1) return true;
        index++;
    }
    return false;
}
