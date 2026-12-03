#include<bits/stdc++.h>
using namespace std;

#define VVI vector<vector<int>>
#define VI vector<int>

//Approach 1: Brute Force
bool isValid(int v,VVI& adj, VI& color)
{
    for(int i=0; i<v; i++)
    {
        for(int x : adj[i])
        {
            if(color[i]==color[x])
                return false;
        }
    }
    return true;
}

bool generate(int v,int V, int m ,VVI& adj, VI& color)
{
    if(v==V)
        return isValid(V,adj,color);
    for(int i=1; i<=m; i++)
    {
        color[v]=i;
        if(generate(v+1,V,m,adj,color))
            return true;
        color[v]=0;
    }
    return false;
}
bool bruteForceColoring(VVI& adj, int m)
{
    int v = adj.size();
    VI color(v,0);
    return generate(0,v,m,adj,color);
}

// Approach 2: Backtracking
bool isSafe(int v, int c, VVI& adj, VI& color)
{
    for(int nei : adj[v])
    {
        if(color[nei]==c)
            return false;
    }
    return true;
}

bool solve(int v, int V, int m, VVI& adj, VI& color)
{
    if(v==V)
        return true;
    for(int c=1; c<=m; c++)
    {
        if(isSafe(v,c,adj,color))
        {
            color[v]=c;
            if(solve(v+1,V,m,adj,color))
                return true;
            color[v]=0;
        }
    }
    return false;
}

bool backtracking(int V, VVI& adj, int m)
{
    VI color(V,0);
    return solve(0,V,m,adj,color);
}

int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    int v,e,m;
    cin>>v>>e>>m;
    vector<vector<int>> adj(v);
    for(int i=0; i<e; i++)
    {
        int u,vx;
        cin>>u>>vx;
        adj[u].push_back(vx);
        adj[vx].push_back(u);
    }
    bool ans=backtracking(v,adj,m);
    cout<<(ans==1?"True":"False");
    return 0;
}