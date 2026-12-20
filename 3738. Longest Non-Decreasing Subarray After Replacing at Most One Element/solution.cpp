#include"solution.h"
#include<iostream>

using namespace std;

int Solution::longestSubarray(vector<int>& nums) {
    int n = nums.size();
    vector<int> prefix(n,1), postfix(n,1);
    for(int i=1;i<n;i++)
    {
        if(nums[i] >= nums[i-1]) prefix[i] = prefix[i-1] + 1;
        if(nums[n-i] >= nums[n-1-i]) postfix[n-1-i] = postfix[n-i] +1;
    }
    int res =0;
    for(int i = 0;i<n;i++)
    {
        int L = (i>0) ? prefix[i-1]:0;
        int R = (i<n-1) ? postfix[i+1]:0;
        int mid = max(L,R) +1;
        if(L!=0 && R!=0 && nums[i+1] >= nums[i-1]) mid = L+R+1;
        if(res < mid) res = mid;
    }
    return res;
}
