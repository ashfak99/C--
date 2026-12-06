#include<bits/stdc++.h>
using namespace std;

#define VVI vector<vector<int>>
#define VB vector<bool>

// Approach 1: Per-vertex DFS
void dfs(int u,int curr,const VVI& adj, VVI& result, VB& visited)
{
    for(int nxt:adj[curr])
    {
        if(!visited[nxt])
        {
            visited[nxt]=true;
            result[nxt].push_back(u);
            dfs(u,nxt,adj,result,visited);
        }
    }
}
VVI ancestorDAG(const VVI& adj)
{
    int v=adj.size();
    VVI result(v);
    
    for(int i=0; i<v; i++)
    {
        VB visited(v,false);
        visited[i]=true;
        dfs(i,i,adj,result,visited);
    }

    return result;
}

void print(const VVI& result)
{
    cout<<"Ancestor : \n";
    for(auto ar1 : result)
    {
        for(int x : ar1)
        {
            cout<<x<<" ";
        }
        cout<<"\n";
    }
}

int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);

    int vet, edge;
    cin>>vet>>edge;

    VVI adj(vet);
    for(int i=0; i<edge; i++)
    {
        int u, v;
        cin>>u>>v;

        adj[u].push_back(v);
    }

    VVI result = ancestorDAG(adj);
    print(result);
    return 0;
}