#include<bits/stdc++.h>
using namespace std;

#define VVI vector<vector<int>>
#define VB vector<bool>

//Approach 1
bool dfs(const VVI& adj, int start, VB& visited, VB& inPath)
{
    visited[start]=true;
    inPath[start]=true;
    for(int x : adj[start])
    {
        if(inPath[x]==true)
            return true;
        if(!visited[x] && dfs(adj,x,visited,inPath))
            return true;
    }
    inPath[start]=false;
    return false;
}
bool isCycleContain(VVI& adj)
{
    int v=adj.size();

    if(v==0)
        return false;

    VB visited(v,false), inPath(v,false);

    for(int i=0; i<v; i++)
    {
        if(visited[i]==false && dfs(adj,i,visited,inPath))
            return true;
    }
    return false;
}
int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    int v,e;
    cin>>v>>e;
    vector<vector<int>> adj(v);
    for(int i=0; i<e; i++)
    {
        int u,vx;
        cin>>u>>vx;
        adj[u].push_back(vx);
    }   
    bool result = isCycleContain(adj);
    cout<<(result==true?"True":"False");
    return 0;
}