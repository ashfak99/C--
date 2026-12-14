#include<iostream>
#include<vector>

using namespace std;

#define VVI vector<vector<int>>

int main(int argc, char const *argv[])
{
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
    return 0;
}