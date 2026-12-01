#include<iostream>
#include<vector>
#include<unordered_map>
#include<algorithm>
#include<climits>

using namespace std;

#define VVI vector<vector<int>>

string makeKey(int curr, vector<int> rem)
{
    sort(rem.begin(), rem.end());
    string key=to_string(curr)+":";
    for(int city:rem)
    {
        key += to_string(city)+" ";
    }
    return key;
}

int tspMemo(int curr, vector<int>& rem, const VVI& dist, int start, unordered_map<string, int>& memo)
{
    if(rem.empty())
    {
        return dist[curr][start];
    }
    string key = makeKey(curr,rem);

    if(memo.find(key) != memo.end())
        return memo[key];
    
    int ans=INT_MAX;

    for(int i=0; i<rem.size(); i++)
    {
        int nextCity=rem[i];
        vector<int> nextRem = rem;
        nextRem.erase(nextRem.begin()+i);
        int cost = dist[curr][nextCity] + tspMemo(nextCity, nextRem, dist, start, memo);
        ans=min(ans,cost);
    }
    return memo[key]=ans;
}

int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    int n;
    //cout<<"Please enter the number of vertices : ";
    cin>>n;
    VVI adjacent(n,vector<int>(n,0));

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<n; j++)
        {
            cin>>adjacent[i][j];
        }
    }

    unordered_map<string, int> memo;
    vector<int> rem;
    for(int i = 1; i < n; i++)
    {
        rem.push_back(i);
    }

    int ans = tspMemo(0,rem,adjacent,0,memo);
    cout<<"Minimum cost : "<<ans;
    return 0;
}