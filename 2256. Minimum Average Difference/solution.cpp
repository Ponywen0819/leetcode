#include"solution.h"
#include<iostream>

using namespace std;

int Solution::minimumAverageDifference(vector<int>& nums)
{
    int n = nums.size();
    if(n < 2) return 0;
    vector<long long> prefix(nums.size(),0);
    long long acc =0;
    for(int i =0;i<n;i++)
    {
        acc+=nums[i];
        prefix[i] = acc;   
    }

    int min_index = 0;
    long long min_diff = INT64_MAX;
    for(int i=0;i<n;i++){
        long long avg_left = prefix[i] / (i+1);
        long long avg_right =( prefix[n-1] - prefix[i]) / (n-i-1);
        int diff = abs(avg_left- avg_right);
        if( diff< min_diff)
        {
            min_diff = diff;
            min_index = i;
        }
    }
    return min_index;
}