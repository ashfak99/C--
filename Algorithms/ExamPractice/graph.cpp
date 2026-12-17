#include<iostream>
#include<vector>
#include<queue>

using namespace std;

const int INF=1e9;

using VVI = vector<vector<int>>;
using VB = vector<bool>;
using VI = vector<int>;
using QI = queue<int>;
using PI = pair<int,int>;
using VVPI = vector<vector<PI>>;
using VPI = vector<PI>;
using VVVI = vector<vector<vector<int>>>;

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

    void print(string name,VPI nums)
    {
        cout<<"\n\t"<<name<<" : ";
        for(PI n:nums)
            cout<<n.first<<"-"<<n.second<<"-->>";
    }

    int primsAlgorithm(VVPI& adj, VPI& result)
    {
        int n=adj.size();
        priority_queue<PI, vector<PI>, greater<PI>> pq;
        pq.push({0,0});
        VB visited(n,false);
        int sum=0;
        while (!pq.empty())
        {
            PI p = pq.top();
            pq.pop();
            int u=p.second;
            int w=p.first;
            if(visited[u])
                continue;
            visited[u]=true;
            sum+=w;

            if(u!=0 || w!=0)
                result.push_back({u,w});
            for(PI& temp : adj[u])
            {
                int v = temp.second;
                int vw = temp.first;
                if(!visited[v])
                    pq.push({vw,v});
            }
        }
        return sum;
    }

    VVI floydWarshall(VVI& weight)
    {
        int n = weight.size();
        VVVI d(n+1,VVI(n,VI(n,0)));

        for(int i=0; i<n; i++)
            for(int j=0; j<n; j++)
                d[0][i][j]=weight[i][j];
        
        for(int k=0; k<n; k++)
            for(int i=0; i<n; i++)
                for(int j=0; j<n; j++)
                    if(d[k][i][k]<INF && d[k][k][j]<INF && (d[k][i][k] + d[k][k][j]) < d[k][i][j])
                        d[k+1][i][j]=d[k][i][k] + d[k][k][j];
                    else
                        d[k+1][i][j]=d[k][i][j];
        
        return d[n];
    }
};

int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    int vtx,edge;
    cin>>vtx>>edge;

    VVI adj(vtx);
    VVPI weightedAdj(vtx);
    for (int i = 0; i < edge; i++)
    {
        int u,v,w;
        cin>>u>>v>>w;
        adj[u].push_back(v);
        adj[v].push_back(u);
        weightedAdj[u].push_back({w,v});
        weightedAdj[v].push_back({w,u});
    }

    Graph g;
    cout<<"Graph";
    VI bfs_result=g.bfs(adj);
    g.print("BFS",bfs_result);

    VI dfs_result=g.dfs(adj);
    g.print("DFS",dfs_result);

    VPI result;
    int mst = g.primsAlgorithm(weightedAdj,result);
    cout<<"\n\tMst : "<<mst;
    g.print("Prim's Algorithm",result);
    
    return 0;
}