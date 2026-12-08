#include"solution.h"
#include<iostream>

using namespace std;

string Solution::resultingString(string s) 
{
    int n = s.size();
    string ans =s.substr(0,1);
    for(int i=1;i<n;i++)
    {   
        int diff = ans.size() > 0 ? abs(ans.back() - s[i]) : 0;
        if(diff == 1 || diff == 25)
        {
            ans.pop_back();
        }
        else
        {
            ans.push_back(s[i]);    
        }
        
    }
    return ans;
}