#include<bits/stdc++.h>
using namespace std;

#define VVVI vector<vector<vector<int>>>
#define VI vector<int>
#define VB vector<bool>

class Solution {
  public:
    int primMST(VVVI &adj) {
        int vt=adj.size();

        priority_queue<VI,vector<VI>,greater<VI>> pq;

        pq.push({0,0});

        VB inMST(vt,false);

        int sum=0;
        while (!pq.empty())
        {
            VI p = pq.top();
            pq.pop();
            int v=p[1];
            int c=p[0];

            if(inMST[v])
                continue;
            
            inMST[v]=true;
            sum+=c;

            for(VI temp : adj[v])
            {
                int neighbour=temp[0];
                int neighbour_wt=temp[1];

                if(!inMST[neighbour])
                    pq.push({neighbour_wt,neighbour});
            }
        }
        return sum;
    }
};

int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);  
    
    int vtx,edge;
    cin>>vtx>>edge;

    VVVI adj(vtx);
    for(int i=0; i<edge; i++)
    {
        int u,v,c;
        cin>>u>>v>>c;
        adj[u].push_back({v,c});
        adj[v].push_back({u,c});
    }

    Solution s;
    int ans = s.primMST(adj);
    cout<<"MST : "<<ans;
    return 0;
}