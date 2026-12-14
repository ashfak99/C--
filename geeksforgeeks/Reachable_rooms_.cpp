
#include <bits/stdc++.h>
using namespace std;

#define VVI vector<vector<int>>
#define VI vector<int>
#define VB vector<bool>

void dfsForward(int u, const VVI& adj, VB& visited, VI& order)
{
    visited[u] = true;

    for(int v : adj[u])
    {
        if(!visited[v])
            dfsForward(v, adj, visited, order);
    }

    order.push_back(u);
}

void dfsBackward(int u, const VVI& revAdj,
                 VB& visitedRev, VI& component,
                 int componentId, int& sz)
{
    visitedRev[u] = true;
    component[u] = componentId;
    sz++;

    for(int v : revAdj[u])
    {
        if(!visitedRev[v])
        {
            dfsBackward(v, revAdj, visitedRev,
                        component, componentId, sz);
        }
    }
}

int countRooms(const VVI& adj)
{
    int n = adj.size() - 1;

    if(n <= 0)
        return 0;

    VB visited(n + 1, false);
    VI order;

    for(int i = 1; i <= n; i++)
    {
        if(!visited[i])
            dfsForward(i, adj, visited, order);
    }

    VVI revAdj(n + 1);

    for(int i = 1; i <= n; i++)
    {
        for(int x : adj[i])
            revAdj[x].push_back(i);
    }

    VB visitedRev(n + 1, false);
    VI component(n + 1, -1);
    VI componentSize;

    int sccCount = 0;

    for(int i = (int)order.size() - 1; i >= 0; i--)
    {
        int node = order[i];

        if(!visitedRev[node])
        {
            int sz = 0;

            dfsBackward(node, revAdj, visitedRev,
                        component, sccCount, sz);

            componentSize.push_back(sz);
            sccCount++;
        }
    }

    VB hasOutgoing(sccCount, false);

    for(int u = 1; u <= n; u++)
    {
        for(int v : adj[u])
        {
            int cu = component[u];
            int cv = component[v];

            if(cu != cv)
                hasOutgoing[cu] = true;
        }
    }

    int sinkCount = 0;
    int answer = 0;

    for(int i = 0; i < sccCount; i++)
    {
        if(!hasOutgoing[i])
        {
            sinkCount++;
            answer = componentSize[i];
        }
    }

    return (sinkCount == 1) ? answer : 0;
}

int edgeToAdj(const VVI& edges, int vtx)
{
    VVI adj(vtx + 1);

    for(const auto& edge : edges)
    {
        int u = edge[0];
        int v = edge[1];

        adj[u].push_back(v);
    }

    return countRooms(adj);
}

int main()
{
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int vtx, edge;
    cin >> vtx >> edge;

    VVI gates;

    for(int i = 0; i < edge; i++)
    {
        int u, v;
        cin >> u >> v;
        gates.push_back({u, v});
    }

    cout << "Rooms : " << edgeToAdj(gates, vtx);

    return 0;
}
