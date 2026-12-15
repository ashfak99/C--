#include<bits/stdc++.h>
using namespace std;

#define VVI vector<vector<int>>
#define VI vector<int>
#define VB vector<bool>

void bfs(VVI& adj, int start, VB& visited, VI& result, VI& distance)
{
    queue<int> q;
    q.push(start);

    while(!q.empty())
    {
        int u=q.front();
        q.pop();
        visited[u]=true;
        result.push_back(u);

        for(int v : adj[u])
            if(!visited[v])
            {
                q.push(v);
                distance[v]=distance[u]+1;
            }
    }
}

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
        adj[v].push_back(u);
    }
    int x;
    cin>>x;

    VI result ;
    VB visited(vtx,false);
    VI distance(vtx,0);
    bfs(adj,0,visited,result,distance);
    for(int& r : result)
        cout<<r<<" ";
    cout<<"\nDistance ";
    for(int& d : distance)
        cout<<d<<" ";
    
    cout<<"\n\nResult : "<<distance[x];
    return 0;
}