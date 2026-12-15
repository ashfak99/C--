#include<iostream>
#include<vector>
#include<queue>

using namespace std;

#define VVI vector<vector<int>>
#define VB vector<bool>
#define VI vector<int>
#define QI queue<int>

class Graph{
    void _dfs(VVI& adj, VB& visited, int start, VI& result)
    {
        visited[start]=true;
        result.push_back(start);
        for(int v : adj[start])
            if(!visited[v])
                _dfs(adj,visited,v,result);
    }

public:
    VI bfs(VVI& adj)
    {
        int vtx=adj.size();
        QI qu;
        int start=0;
        qu.push(start);

        VB visited(vtx,false);
        VI result;
        while(!qu.empty())
        {
            int u=qu.front();
            qu.pop();
            visited[u]=true;
            result.push_back(u);
            for(int v : adj[u])
                if(!visited[v])
                    qu.push(v);
        }
        return result;
    }

    VI dfs(VVI& adj)
    {
        int vtx=adj.size();
        VB visited(vtx,false);
        VI result;
        _dfs(adj,visited,0,result);

        return result;
    }

    void print(string name,VI nums)
    {
        cout<<"\n\t"<<name<<" : ";
        for(int n:nums)
            cout<<n<<" ";
    }
};

int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    int vtx,edge;
    cin>>vtx>>edge;

    VVI adj(vtx);
    for (int i = 0; i < edge; i++)
    {
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    Graph g;
    cout<<"Graph";
    VI bfs_result=g.bfs(adj);
    g.print("BFS",bfs_result);

    VI dfs_result=g.dfs(adj);
    g.print("DFS",dfs_result);
    return 0;
}