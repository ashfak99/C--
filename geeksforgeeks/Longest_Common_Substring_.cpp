#include<bits/stdc++.h>
using namespace std;

using VVI = vector<vector<int>>;
using VI = vector<int>;
class Solution {
  public:
    int longCommSubstr(string& s1, string& s2) {
        int n=s1.size();
        int m = s2.size();
        VVI dp(n+1, VI(m+1,0));
        for(int i=0; i<=m; i++) dp[0][i]=0;
        for(int i=0; i<=n; i++) dp[i][0]=0;

        int ans=0;
        for(int i=1; i<=n; i++)
        {
          for(int j=1; j<=m; j++)
          {
            if(s1[i-1]==s2[j-1])
            {
              dp[i][j] = 1 + dp[i-1][j-1];
              ans=max(ans,dp[i][j]);
            }
            else
              dp[i][j]=0;
          }
        }
        return ans;
    }
};

int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);

    string str1, str2;
    cin>>str1>>str2;

    Solution s;
    int result = s.longCommSubstr(str1,str2);
    cout<<"Longest common substring : "<<result;
    return 0;
}