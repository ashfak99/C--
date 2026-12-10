#include<bits/stdc++.h>
using namespace std;

#define VVI vector<vector<int>>
#define PI pair<int,int>
#define VI vector<int>
#define QP queue<PI>

class Solution {
  public:
    int shortCycle(vector<vector<int>>& adj) {
        int n=adj.size();
        int ans=INT_MAX;
        for(int src=0; src<n; src++)
        {
            VI dist(n,-1);
            QP q;

            dist[src]=0;
            q.push({src,-1});

            while (!q.empty())
            {
                PI x = q.front();
                q.pop();
                for(int v : adj[x.first])
                {
                    if(dist[v]==-1)
                    {
                        dist[v]=dist[x.first]+1;
                        q.push({v,x.first});
                    }
                    else if(v != x.second)
                    {
                        ans=min(ans, dist[x.first]+dist[v]+1);
                    }
                }
            }
        }
        return ans==INT_MAX?-1:ans;
    }
};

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
        adj[v].push_back(u);
    }
    
    Solution s;
    int ans=s.shortCycle(adj);

    cout<<"Shortest Cycle: "<<ans;
    return 0;
}