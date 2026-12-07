#include"solution.h"
#include<iostream>
#include<unordered_map>
#include<queue>

using namespace std;

vector<vector<int>> Solution::validArrangement(vector<vector<int>> &pairs){
    vector<int> stack;
    unordered_map<int, queue<int>> adj;
    unordered_map<int, int> degree;
    int the_one =pairs[0][0];
    for(int i =0;i<pairs.size();i++)
    {
        int u = pairs[i][0], v = pairs[i][1];
        adj[u].push(v);
        degree[u] += 1;
        degree[v] -= 1;
    }

    for(auto &e:degree)
    {
        if(e.second == 1){ the_one = e.first; break;}
    }

    vector<int> pior;
    pior.push_back(the_one);
    while (!pior.empty())
    {
        int curr = pior.back();
        if(adj[curr].empty())
        {
            pior.pop_back();
            stack.push_back(curr);
        }
        else
        {
            pior.push_back(adj[curr].front());
            adj[curr].pop();
        }
    }    
    
    vector<vector<int>> ans;
    for(int i = stack.size() - 1;i > 0;i--)
    {
        ans.push_back(vector<int>({stack[i], stack[i - 1]}));
    }
    return ans;
}