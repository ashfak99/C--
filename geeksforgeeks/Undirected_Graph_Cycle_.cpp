#include<bits/stdc++.h>
using namespace std;


//Approach 1: DFS + Parenting
bool dfs(int u, int parent, vector<int> adj[], vector<bool>& visited)
{
    visited[u]=true;
    for(int v : adj[u])
    {
        if(!visited[v])
        {
            if(dfs(v,u,adj,visited))
                return true;
        }
        else if(v != parent)
        {
            return true;
        }
    }
    return false;
}

bool isCycle(vector<int> adj[], int v)
{
    vector<bool> visited(v,false);
    for (int i = 0; i < v; i++)
    {
        if(!visited[i])
        {
            if(dfs(i,-1,adj,visited))
                return true;
        }
    }
    return false;
}

//Approach 2: BFS + Parenting
bool bfs(vector<int> adj[], int start, vector<bool>& visited)
{
    queue<pair<int,int>> que;
    visited[start]=true;
    que.push({start,-1});

    while (!que.empty())
    {
        int node = que.front().first;
        int parent = que.front().second;
        que.pop();
        for(int v : adj[node])
        {
            if(!visited[v])
            {
                visited[v]=true;
                que.push({v,node});
            }
            else if(v != parent)
            {
                return true;
            }
        }
    }
    return false;
}

bool isCycleBFS(vector<int> adj[], int v)
{
    vector<bool> visited(v,false);
    for(int i=0; i<v; i++)
    {
        if(!visited[i] && bfs(adj,i,visited))
            return true;
    }
    return false;
}

//Approach 3: DSU

class DSU
{
    vector<int> parent, size;
 public:
    DSU(int n)
    {
        parent.resize(n);
        size.assign(n, 1);
        for(int i=0; i<n; i++) parent[i]=i;
    }
    int find(int x)
    {
        if(parent[x]==x)
            return x;
        return parent[x]=find(parent[x]);
    }

    bool unite(int a, int b)
    {
        a = find(a);
        b = find(b);
        if(a==b) return false;

        if(size[a]<size[b]) swap(a,b);
        parent[b]=a;
        size[a]+=size[b];
        return true;
    }
};

bool isCycleDSU(vector<int> adj[], int v)
{
    DSU dsu(v);
    for(int i=0; i<v; i++)
    {
        for(int x : adj[i])
        {
            if(i<x)
            {
                if(!dsu.unite(i,x)) return true;
            }
        }
    }
    return false;
}

int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);

    int v,e;
    cin>>v>>e;

    vector<int> adj[v];
    for(int i=0; i<e; i++)
    {
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    bool isCycl = isCycleBFS(adj,v);
    cout<<isCycl;
    return 0;
}