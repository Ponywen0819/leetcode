#include"solution.h"
#include<iostream>
#include<unordered_map>
using namespace std;

int Solution::minimumBuckets(string hamsters)
{
    int ans=0;
    int n = hamsters.size();
    for(int i=0;i<=n;i++)
    {   
        char c = hamsters[i];
        if(c != 'H') continue;

        if(i+1<n && hamsters[i+1] != 'H')
        {
            ans++;
            i+=2;
        }
        else if(i > 0 && hamsters[i-1] != 'H')
        {
            ans++;
        }
        else
        {
            return -1;
        }

    }

    return ans;
}