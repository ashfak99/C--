#include<bits/stdc++.h>
using namespace std;

#define VVVI vector<vector<vector<int>>>

class Solution {
  public:
    int findMinCycle(VVVI& adj) {
        int n = adj.size();
        const int INF = 1e9;
        vector<vector<int>> edgeW(n, vector<int>(n, INF));
        for (int u = 0; u < n; u++) {
            for (auto& e : adj[u]) {
                int v = e[0], w = e[1];
                edgeW[u][v] = min(edgeW[u][v], w);
                edgeW[v][u] = min(edgeW[v][u], w);
            }
        }
        vector<vector<int>> dist = edgeW;
        for (int i = 0; i < n; i++) dist[i][i] = 0;

        int ans = INF;

        for (int k = 0; k < n; k++) {
            for (int i = 0; i < k; i++) {
                for (int j = i + 1; j < k; j++) {
                    if (edgeW[i][k] < INF && edgeW[k][j] < INF && dist[i][j] < INF) {
                        ans = min(ans, dist[i][j] + edgeW[i][k] + edgeW[k][j]);
                    }
                }
            }
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (dist[i][k] < INF && dist[k][j] < INF)
                        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
        return ans;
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
    int ans=s.findMinCycle(adj);
    cout<<"Ans : "<<ans;
    return 0;
}