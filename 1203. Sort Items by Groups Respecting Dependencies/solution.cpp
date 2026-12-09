#include"solution.h"
#include<iostream>
#include<queue>
using namespace std;

vector<int> toposort(int n, vector<int>& degree,vector<vector<int>>& adj)
{
    vector<int> ans;

    queue<int> q;
    for(int i=0;i<n;i++)
    {
        if(degree[i] != 0) continue;
        q.push(i);
    }
    while (!q.empty())
    {
        int current_select = q.front();
        q.pop();
        ans.push_back(current_select);
        auto& current_depen = adj[current_select];
        for(int i = 0 ;i< current_depen.size();i++)
        {
            int next = current_depen[i];
            degree[next]--;
            if(degree[next] == 0) q.push(next);
        }
    }
    if(ans.size() != n) return{};
    return ans;
}

vector<int> Solution::sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) 
{
    int along_group_index = m;
    for(int i=0;i< n;i++)
    {
        if(group[i] == -1) group[i] = along_group_index++;
    }

    vector<vector<int>> group_adj(along_group_index);
    vector<int> group_degree(along_group_index);
    vector<vector<int>> item_adj(n);
    vector<int> item_degree(n);
    
    for(int i =0;i<n;i++)
    {
        int current_group = group[i];
        item_degree[i] = beforeItems[i].size();
        for(auto &bf:beforeItems[i])
        {
            item_adj[bf].push_back(i);
            
            int bf_group = group[bf];
            if(bf_group == current_group) continue;
            group_adj[bf_group].push_back(current_group);
            group_degree[current_group]++;
        }                    
    }

    vector<int> group_topo = toposort(along_group_index,group_degree, group_adj);
    vector<int> item_topo = toposort(n,item_degree,item_adj);

    if(group_topo.empty() || item_topo.empty()) return {};

    vector<vector<int>> group_item(along_group_index);
    for(int i=0;i<n;i++)
    {
        int current_item = item_topo[i];
        int current_group = group[current_item];
        group_item[current_group].push_back(current_item);
    }

    vector<int> ans;
    for(int i=0;i<group_topo.size();i++)
    {
        vector<int> &item_group = group_item[group_topo[i]]; 
        for(int j=0;j<item_group.size();j++)
        {
            ans.push_back(item_group[j]);
        }
    }    
    return ans;
}
