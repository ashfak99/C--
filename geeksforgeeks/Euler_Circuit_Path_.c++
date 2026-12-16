#include<bits/stdc++.h>
using namespace std;

#define VVI vector<vector<int>>
#define VI vector<int>
#define VB vector<bool>

class Solution {
public:
    int isEulerCircuit(VVI& adj) {
        int n = adj.size();
        VI degree(n);
        int start = -1;

        for (int i = 0; i < n; i++) {
            degree[i] = adj[i].size();
            if (degree[i] > 0) start = i;
        }

        if (start == -1) return 2;

        VB visited(n, false);
        queue<int> q;
        q.push(start);
        visited[start] = true;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }

        for (int i = 0; i < n; i++)
            if (degree[i] > 0 && !visited[i]) return 0;

        int oddCount = 0;
        for (int d : degree) if (d % 2 != 0) oddCount++;

        if (oddCount == 0) return 2;
        if (oddCount == 2) return 1;
        return 0;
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

    int result=s.isEulerCircuit(adj);
    cout<<"Result "<<result;
    return 0;
}