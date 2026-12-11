#include<bits/stdc++.h>
using namespace std;

#define VVI vector<vector<int>>
#define VI vector<int>

class Solution {
    void dfs(VVI& adj, VI& depth, int v, int par=-1)
    {
        for(int child : adj[v])
        {
            if(child==par)
                continue;
            
            depth[child]=depth[v]+1;
            dfs(adj,depth,child,v);
        }
    }
  public:
    int diameter(VVI& adj) {
        int v=adj.size();
        VI depth(v,0);
        dfs(adj,depth,0);

        int max_depth=-1;
        int max_depth_node;

        for(int i=0; i<v; i++)
        {
            if(depth[i]>max_depth)
            {
                max_depth=depth[i];
                max_depth_node=i;
            }
            depth[i]=0;
        }
        dfs(adj,depth,max_depth_node);
        max_depth=-1;
        for(int i=0; i<v; i++)
            if(depth[i]>max_depth)
                max_depth=depth[i];
        
        return max_depth;
    }
};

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

    Solution s;
    int ans = s.diameter(adj);
    cout<<"Diameter : "<<ans;
    return 0;
}