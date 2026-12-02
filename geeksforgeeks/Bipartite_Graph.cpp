#include<bits/stdc++.h>
using namespace std;

bool checkBipartiteBFS(vector<int> adj[], int curr, vector<int>& color, int currColor)
{
    queue<int> q;
    q.push(curr);
    color[curr]=currColor;

    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for(int &v : adj[u])
        {
            if(color[v]==color[u])
                return false;
            else if(color[v]==-1)
            {
                color[v]=1-color[u];
                q.push(v);
            }
        }
    }
    return true;
}
bool bipartiteBFS(vector<int> adj[], int v)
{
    vector<int> color(v,-1);
    for(int i=0; i<v; i++)
    {
        if(color[i]==-1)
            if(checkBipartiteBFS(adj,i,color,1)==false)
                return false;
    }
    return true;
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
    bool result = bipartiteBFS(adj,v);
    cout<<result;
    return 0;
}