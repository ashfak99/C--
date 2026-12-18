
#include <bits/stdc++.h>
using namespace std;

using VVI = vector<vector<int>>;
using VVVI = vector<vector<vector<int>>>;
using VI = vector<int>;
using PLI = pair<long long, int>;

const long long INF = 1e18;

VI shortestPath(VVVI& adj, int source, int destination)
{
    int V = adj.size();

        vector<long long> dist(V + 1, INF);

        priority_queue<PLI, vector<PLI>, greater<PLI>> pq;

        dist[destination] = 0;
        pq.push({0, destination});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (d != dist[u])
                continue;

            for (auto &edge : adj[u - 1]) {
                int v = edge[0];
                int w = edge[1];

                if (d + w < dist[v]) {
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[source] == INF)
            return {-1};

        VI path;
        int u = source;

        path.push_back(u);

        while (u != destination) {
            int nextVertex = -1;

            for (auto &edge : adj[u - 1]) {
                int v = edge[0];
                int w = edge[1];

                if (dist[u] == dist[v] + w) {
                    if (nextVertex == -1 || v < nextVertex)
                        nextVertex = v;
                }
            }

            if (nextVertex == -1)
                return {-1};

            u = nextVertex;
            path.push_back(u);
        }

        return path;
}

int main()
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    int vtx, edge;
    cin >> vtx >> edge;

    VVVI adj(vtx + 1);

    for (int i = 0; i < edge; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    int source, destination;
    cin >> source >> destination;

    VI ans = shortestPath(adj, source, destination);

    for (int x : ans)
        cout << x << " ";

    return 0;
}
