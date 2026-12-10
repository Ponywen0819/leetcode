#include"solution.h"
#include<iostream>
#include<unordered_map>
using namespace std;

vector<int> Solution::arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
    unordered_map<int,int> hash;
    for(int i=0;i<nums.size();i++)
    {
        hash[nums[i]] = i;
    }

    for(auto& op:operations)
    {
        int target = op[0], value = op[1];
        int target_index = hash[target];
        nums[target_index] = value;
        hash[value] = target_index;
    }
    return nums;
}
    
