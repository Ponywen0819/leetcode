#include"solution.h"
#include<iostream>
#include<unordered_map>
using namespace std;

#define FIND(a,b) while (a != b[a]) a = b[a] = b[b[a]];


string Solution::smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
    vector<int> root(s.size());
    vector<int> parent(s.size());
    vector<int> rank(s.size(), 0);

    for(int i=0;i<s.size();i++)
    {
        parent[i] = i;
    }

    for(auto& pair:pairs)
    {
        int a = pair[0], b = pair[1];
        FIND(a,parent);
        FIND(b,parent);
        if(a == b) continue;

        if(rank[a] < rank[b]) swap(a,b);
        parent[b] = a;
        if(rank[a] == rank[b]) rank[a]++;        
    }

    vector<string> group(s.size());
    for(int i=0;i<s.size();i++) {
        int root_i = i;
        FIND(root_i,parent);
        root[i] = root_i;
        group[root_i] += s[i];
    }
    for(int i=0;i<s.size();i++) sort(group[i].begin(),group[i].end(),greater<>());

    for(int i=0;i<s.size();i++)
    {
        int root_i = root[i];
        char& curr = group[root_i].back();
        s[i] = curr;
        group[root_i].pop_back();
    }
    return s;
}