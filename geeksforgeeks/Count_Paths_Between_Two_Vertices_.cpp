#include<bits/stdc++.h>
using namespace std;

#define VVI vector<vector<int>>

#define LLO long long

#define VLL vector<LLO>

static constexpr int MOD = 1e9 + 7;

void printGraph(VVI& adj)
{
    int v=adj.size();
    for(int i=0; i<v; i++)
    {
        cout<<i<<" -> ";
        for(int x : adj[i])
        {
            cout<<x<<" ";
        }
        cout<<"\n";
    }
}

// Approach 1 : DFS
LLO dfs(VVI& adj, int curr, int dest)
{
    if(curr == dest)
        return 1;
    
    LLO paths = 0;
    for(int nxt : adj[curr])
    {
        paths = (paths + dfs(adj, nxt, dest))%MOD;
    }

    return paths;
}

// Approach 2 : DFS + MEMO

LLO dfs_memo(VVI& adj, int curr, int dest, VLL& dp)
{
    if(curr == dest)
        return 1;
    
    if(dp[curr]!=-1)
        return dp[curr];
    
    LLO paths=0;
    for(int nxt : adj[curr])
    {
        paths = (paths + dfs_memo(adj, nxt,dest,dp)) % MOD;
    }
    return dp[curr]=paths;
}

int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);

    int v,e;
    cin>>v>>e;

    VVI adj(v);
    VLL dp(v,-1);
    for(int i=0; i<e; i++)
    {
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
    }
    LLO result = dfs_memo(adj, 0,4,dp);
    cout<<result;
    return 0;
}