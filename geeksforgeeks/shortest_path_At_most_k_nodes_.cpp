#include<bits/stdc++.h>
using namespace std;

#define VVI vector<vector<int>>
#define VI vector<int>
#define VB vector<bool>
#define PI pair<int,int>
#define VVPI vector<vector<PI>>
#define VLL vector<long long>

int ans = INT_MAX;

void dfs(int st, int dt,VVPI& adj, int cost, int steps, int k, VB& seen)
{
    if(st==dt)
    {
        ans=min(ans,cost);
        return;
    }

    if(steps>k)
        return;
    seen[st]=true;
    for(PI p : adj[st])
    {
        int v = p.first;
        int w = p.second;

        if(seen[v])
            continue;
        dfs(v,dt,adj,cost+w,steps+1,k,seen);
    }
    seen[st]=false;
}

void findCheapestCost(int V, VVI& edges, int src, int dst, int k)
{
    VVPI adj(V);
    for(int i=0; i<edges.size(); i++)
    {
        int u=edges[i][0];
        int v=edges[i][1];
        int c = edges[i][2];
        adj[u].push_back({v,c});
    }
    VB seen(V,false);
    dfs(src,dst,adj,0,0,k,seen);
}

// Approach 2
long long shortestPath(int V, VVI& edges, int src, int dst, int k)
{
    const long long INF=4e18;
    VLL prev(V,INF); 
    prev[src]=0;
    for(int step=0; step<=k; step++)
    {
        VLL CURR=prev;
        bool updated=false;
        for(const auto& e : edges)
        {
            if(prev[e[0]] != INF && prev[e[0]] + e[2]<CURR[e[1]])
            {
                CURR[e[1]]=prev[e[0]] + e[2];
                updated=true;
            }
        }
        prev.swap(CURR);
        if(!updated)
            break;
    }
    return (prev[dst] >= INF / 2) ? -1 : prev[dst];
}

int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    int vtx, edge;
    cin>>vtx>>edge;

    VVI edges;

    for(int i=0; i<edge; i++)
    {
        int u,v,c;
        cin>>u>>v>>c;
        edges.push_back({u,v,c});
    }
    int src,dst,k;
    cin>>src>>dst>>k;
    long long result=shortestPath(vtx,edges,src,dst,k);
    cout<<"Result : "<<result;
    return 0;
}