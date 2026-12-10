#include<bits/stdc++.h>
using namespace std;

#define VI vector<int>
#define PI pair<int,int>
#define UOMP unordered_map<int,PI>

int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);

    int n;
    cin>>n;

    VI silo(n+1);
    for(int i=1; i<=n; i++)
        cin>>silo[i];
    
    int q;
    cin>>q;

    UOMP mp;

    while (q--)
    {
        string op;
        cin>>op;
        if(op=="IN")
        {
            int id,w;
            cin>>id>>w;
            int choosen=0;
            for(int i=1; i<=n; i++)
            {
                if(silo[i]>=w)
                {
                    silo[i]-=w;
                    mp[id]={i,w};
                    choosen=i;
                    break;
                }
            }
            cout<<choosen<<"\n";
        }
        else if(op=="OUT")
        {
            int id;
            cin>>id;
            if(mp.find(id)==mp.end())
            {
                cout<<0<<"\n";
            }
            else{
                PI p=mp[id];
                silo[p.first]+=p.second;
                mp.erase(id);
                cout<<p.first<<"\n";
            }
        }
    }
    long long freesilo=0;
    for(int i=1; i<=n; i++)
    {
        freesilo+=silo[i];
    }
    cout<<"Remaining room: "<<freesilo;
    return 0;
}