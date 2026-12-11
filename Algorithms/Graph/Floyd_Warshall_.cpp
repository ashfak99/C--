#include<iostream>
#include<vector>
#include<climits>
using namespace std;

#define VVVI vector<vector<vector<int>>>
#define VVI vector<vector<int>>
#define VI vector<int>

const int INF = 1e9;

VVI floydWarshal(const VVI& weight)
{
    int v=weight.size();

    VVVI d(v+1,VVI(v,VI(v,0)));

    for (int i = 0; i < v; i++)
        for (int j = 0; j<v; j++)
            d[0][i][j]=weight[i][j];
    
    for(int k=0; k<v; k++)
        for(int i=0; i<v; i++)
            for(int j=0; j<v; j++)
                if(d[k][i][k] < INF && d[k][k][j] < INF && (d[k][i][k] + d[k][k][j]) < d[k][i][j])
                    d[k+1][i][j]=d[k][i][k]+d[k][k][j];
                else
                    d[k+1][i][j]=d[k][i][j];
    
    return d[v];
}

void printResult(VVI& weight)
{
    int n=weight.size();
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<n; j++)
            if(weight[i][j] >= INF)
                cout << "INF ";
            else
                cout << weight[i][j] << " ";
        cout<<"\n";
    }
}

int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    int vtx, edge;
    //cout<<"Please enter the number of vertices and edges : ";
    cin>>vtx>>edge;

    VVI weight(vtx,VI(vtx,INF));
    for(int i=0; i<edge; i++)
    {
        int u,v,w;
        //cout<<"Please enter the both end vertices and weight : ";
        cin>>u>>v>>w;
        weight[u][v]=w;
    }
    for(int i=0; i<vtx; i++)
        weight[i][i] = 0;

    VVI result=floydWarshal(weight);
    printResult(result);
    bool hasNegCycle = false;
    for (int i = 0; i < vtx; i++)
    {
        if (result[i][i] < 0)
        {
            hasNegCycle = true;
            break;
        }
    }

    if (hasNegCycle)
        cout << "Negative weight cycle detected!\n";
    else
        cout << "No negative weight cycle.\n";
    return 0;
}