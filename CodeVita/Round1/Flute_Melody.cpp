#include<bits/stdc++.h>
using namespace std;

// Name: Ashfak Alam
//Username : ashfakalam8423
// Problem : D (TCS CODEVITA ROUND 1)

const int INF = 1e9;

#define vi vector<int>

#define For(v, s, e) for(int v=s; v<e; v++)

int minimumCost(int m1, int m2, const vi& w)
{
    int diff = m1 ^ m2;
    int cost=0;
    int s=w.size();
    For(j,0,s)
    {
        if(diff & (1 << j))
        {
            cost += w[j];
        }
    }
    //cout<<"cost : "<<cost<<"\n";
    return cost;
}

int depthFirstSearch(int idx, int n, int maxBreath, int updatedMask, int abhiKaBreath, const vi& w)
{
    if(idx==n)
        return 0;

    char ch;
    cin>>ch;

    cout<<"ch : "<<ch<<"\n";

    int ans=INF;
    if(ch=='N')
    {
        int k;
        cin>>k;

        cout<<"k : "<<k<<"\n";

        vi masks(k), requiredBreath(k);
        For(i,0,k)
        {
            cin>>masks[i]>>requiredBreath[i];
        }

        For(i,0,k)
        {
            if(abhiKaBreath>=requiredBreath[i])
            {
                int abhiKaCost = minimumCost(updatedMask, masks[i],w);
                int aaneWalaCost = depthFirstSearch(idx+1,n,maxBreath,masks[i],abhiKaBreath-requiredBreath[i],w);

                if(aaneWalaCost != INF)
                {
                    ans = min(ans, abhiKaCost+aaneWalaCost);
                    cout<<"Ans N : "<<ans<<"\n";
                }
                cout<<"Abhi ka cost: "<<abhiKaCost<<"\nAAne wala cost : "<<aaneWalaCost<<"\n";
            }
        }
    }
    else if(ch=='R'){
        int x;
        cin>>x;

        int aglaSans=min(maxBreath, abhiKaBreath + x);
        ans = depthFirstSearch(idx+1, n, maxBreath, updatedMask, aglaSans, w);
        cout<<"Ans R : "<<ans<<"\n";
    }
    cout<<"DFS ANS : "<<ans<<"\n";
    return ans;
}

int solve(int n, int b, vi& w)
{
    int res = depthFirstSearch(0,n,b,0,b,w);
    return (res==INF)?-1:res;
}

int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    int n, h,b;
    cin>>n>>h>>b;

    vi w(h);
    For(i,0,h)
    {
        cin>>w[i];
    }
    cout<<solve(n,b,w);
    return 0;
}