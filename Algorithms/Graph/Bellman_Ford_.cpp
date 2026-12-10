#include<iostream>
#include<vector>
#include<climits>
using namespace std;

#define VVI vector<vector<int>>
#define VI vector<int>
#define PI pair<int,int>
#define VVPI vector<vector<PI>>

bool Bellman_Ford(VVI &adj, int vtx, int edge, int source, VI& dist)
{
    dist[source] = 0;

    for (int i = 1; i < vtx; i++)
    {
        for (int u = 0; u < vtx; u++)
        {
            for (int v = 0; v < vtx; v++)
            {
                int w = adj[u][v];
                if (w != 0 && dist[u] != INT_MAX && dist[u] + w < dist[v])
                {
                    dist[v] = dist[u] + w;
                }
            }
        }
    }

    for (int u = 0; u < vtx; u++)
    {
        for (int v = 0; v < vtx; v++)
        {
            int w = adj[u][v];
            if (w != 0 && dist[u] != INT_MAX && dist[u] + w < dist[v])
            {
                return false;
            }
        }
    }

    return true;
}

bool Bellman_Ford_List(VVPI &adj, int vtx, int source, VI& dist)
{
    dist[source] = 0;

    for (int i = 1; i < vtx; i++)
    {
        for (int u = 0; u < vtx; u++)
        {
            if (dist[u] == INT_MAX) continue;

            for (PI &it : adj[u])
            {
                int v = it.first;
                int w = it.second;

                if (dist[u] + w < dist[v])
                {
                    dist[v] = dist[u] + w;
                }
            }
        }
    }

    for (int u = 0; u < vtx; u++)
    {
        if (dist[u] == INT_MAX) continue;

        for (PI &it : adj[u])
        {
            int v = it.first;
            int w = it.second;

            if (dist[u] + w < dist[v])
            {
                return false;
            }
        }
    }

    return true;
}

int main(int argc, char const *argv[])
{
    int vtx, edge;
    cout<<"Please enter the no of vertices and edges : ";
    cin>>vtx>>edge;

    VVI adj(vtx,VI(vtx,0));
    VVPI adjlist(vtx);
    VI dist(vtx, INT_MAX);

    for(int i=0; i<edge; i++)
    {
        int u,v,w;
        cout<<"Please enter the both end vertices and weight: ";
        cin>>u>>v>>w;
        adj[u][v]=w;
        adjlist[u].push_back({v,w});
    }

    int source;
    cout<<"Please enter the source : ";
    cin>>source;

    bool result=Bellman_Ford_List(adjlist,vtx,source,dist);

    if (result)
        cout << "No negative weight cycle found.\n";
    else
        cout << "Negative weight cycle detected!\n";

    for (int i = 0; i < vtx; i++) 
        cout << "dist[" << i << "] = " << dist[i] << "\n";
    return 0;
}