#include<bits/stdc++.h>
using namespace std;

int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    //freopen("input.txt","r",stdin);
    //freopen("output.txt","w",stdout);
    
    int t;
    cin>>t;
    while (t--)
    {
        int n;
        cin>>n;

        if(n<=3)
        {
            cout<<"-1"<<"\n";
            continue;
        }
        vector<int> p(n+1);
        for(int i=1; i<=n; i++)
            p[i]=i;
        
        swap(p[1],p[4]);

        for(int i=1; i<=n; i++)
            cout<<p[i]<<" ";
        cout<<"\n";
    }
    return 0;
}