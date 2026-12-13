#include<bits/stdc++.h>
using namespace std;

#define VVI vector<vector<int>>
#define VI vector<int>
#define VB vector<bool>

class Solution {
    int result=-1;

    void dfs(int u, VVI& adj, VB& visited, VB& inRecursion, VI& count)
    {
        visited[u]=true;
        inRecursion[u]=true;

        for(int v : adj[u])
        {
            if(!visited[v])
            {
                count[v]=count[u]+1;
                dfs(v,adj,visited,inRecursion,count);
            } else if( inRecursion[v])
            {
                result=max(result, count[u]-count[v]+1);
            }
        }
        inRecursion[u]=false;
    }
  public:
    int longestCycle(vector<vector<int>>& adj) {
        int v=adj.size();

        VB visited(v,false);
        VB inRecursion(v,false);
        VI count(v,1);

        for(int i=0; i<v; i++)
        {
            if(!visited[i])
                dfs(i, adj, visited, inRecursion, count);
        }
        return result;
    }
};

int main(int argc, char const *argv[])
{   
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    int vtx,edge;
    cin>>vtx>>edge;

    VVI adj(vtx);
    for(int i=0; i<edge; i++)
    {
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
    }
    Solution s;
    int result=s.longestCycle(adj);
    cout<<"Result : "<<result;
    return 0;
}