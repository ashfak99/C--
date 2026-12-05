#include<bits/stdc++.h>
using namespace std;

#define VVI vector<vector<int>>
#define VVB vector<vector<bool>>
#define VB vector<bool>
#define VI vector<int>

//Approach 1: Floyd Warshall
int countSscFloydWarshall(const VVI& adj)
{
    int v= adj.size();
    VVB reach(v,VB(v,false));

    for(int i=0; i<v; i++)
    {
        reach[i][i]=true;
        for(int v: adj[i])
            reach[i][v]=true;
    }

    for(int k=0; k<v; k++)
    {
        for(int i=0; i<v; i++)
        {
            if(!reach[i][k])
                continue;
            for(int j=0; j<v; j++)
            {
                if(reach[k][j])
                    reach[i][j]=true;
            }
        }
    }

    VB visited(v,false);
    int sscCount=0;
    for(int i=0; i<v; i++)
    {
        if(visited[i])
            continue;
        sscCount++;
        visited[i]=true;
        for(int j=i+1; j<v; j++)
        {
            if(!visited[j] && reach[i][j] && reach[j][i])
            {
                visited[j]=true;
            }
        }
    }
    return sscCount;
}
//Approach 2: Naive Reachability
void dfs(int curr, VVI& adj, VB& visited)
{
    visited[curr]=true;
    for(int nxt : adj[curr])
        if(!visited[nxt])
            dfs(nxt,adj,visited);
}

int countNaiveSSC(VVI& adj)
{
    int v=adj.size();
    VVB reach(v,VB(v,false));

    for(int u=0; u<v; u++)
    {
        VB visited(v,false);
        dfs(u,adj,visited);
        for(int V=0; V<v; V++)
        {
            reach[u][V]=visited[V];
        }
    }

    VB grouped(v,false);
    int sscCount=0;
    for(int i=0; i<v; i++)
    {
        if(grouped[i])
            continue;
        
        sscCount++;
        grouped[i]=true;
        for (int j = i+1; j < v; j++)
        {
            if(!grouped[j] && reach[i][j] && reach[j][i])
                grouped[j]=true;
        }
        
    }
    return sscCount;
}
//Approach 3: Kosaraju's Algorithm
void dfsForward(int u, const VVI& adj, VB& visited, VI& order)
{
    visited[u]=true;
    for(int v:adj[u])
    {
        if(!visited[v])
        {
            dfsForward(v,adj,visited,order);
        }
    }
    order.push_back(u);
}

void dfsBackward(int u, const VVI& adjRev, VB& visitedRev)
{
    visitedRev[u]=true;
    for(int v : adjRev[u])
        if(!visitedRev[v])
            dfsBackward(v,adjRev,visitedRev);
}

int countSSCkosaraju(const VVI& adj)
{
    int v = adj.size();
    VB visited(v,false);
    VI order;
    order.reserve(v);

    for(int i=0; i<v; i++)
        if(!visited[i])
            dfsForward(i,adj,visited,order);
    
    VVI revAdj(v);
    for(int i=0;i<v; i++)
    {
        for(int x : adj[i])
            revAdj[x].push_back(i);
    }

    VB visitedRev(v,false);
    int sscCount=0;
    for(int i=v-1; i>=0; i--)
    {
        int node=order[i];
        if(!visitedRev[node])
        {
            sscCount++;
            dfsBackward(node,revAdj,visitedRev);
        }
    }
    return sscCount;
}

int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    int vtx, edge;
    cin>>vtx>>edge;

    VVI adj(vtx);
    for(int i=0; i<edge; i++)
    {
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
    }
    int ans = countSSCkosaraju(adj);
    cout<<"Kosaraju : "<<ans;
    return 0;
}