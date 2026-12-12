#include<bits/stdc++.h>
using namespace std;

#define VVI vector<vector<int>>
#define VI vector<int>
#define QI queue<int>


// Approach 1
int height=0;

void dfs(int node, int depth, VVI& adj,int parent=-1)
{
    height=max(height,depth);
    for(int v: adj[node])
    {
        if(v==parent)
            continue;
        dfs(v,depth+1,adj,node);
    }
}

VI minHeightRoot(VVI& adj)
{
    int v=adj.size();
    VI result;
    int minHeight=INT_MAX;
    for(int i=0; i<v; i++)
    {
        height=0;
        dfs(i,0,adj);
        if(height==minHeight)
        {
            result.push_back(i);
        }
        else if(height<minHeight){
            result.clear();
            result.push_back(i);
            minHeight=height;
        }
    }
    return result;
}

// Approach 2

VI minHeightRoot_2(VVI& adj)
{
    int v=adj.size();

    if(v==1)
        return {0};
    VI inDegree(v,0);

    for(auto vec : adj)
        for(int v : vec)
            inDegree[v]++;
    
    VI result;
    QI que;

    for(int i=0; i<v; i++)
        if(inDegree[i]==1)
            que.push(i);
    
    while(v>2)
    {
        int size=que.size();
        v-=size;
        while(size--)
        {
            int u=que.front();
            que.pop();

            for(int& v : adj[u])
            {
                inDegree[v]--;
                if(inDegree[v]==1)
                    que.push(v);
            }
        }
    }
    while (!que.empty())
    {
        result.push_back(que.front());
        que.pop();
    }
    
    return result;
}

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
    cout<<"Min Height : ";
    VI result = minHeightRoot_2(adj);
    for(int x: result)
    {
        cout<<x<<" ";
    }
    return 0;
}