#include<bits/stdc++.h>
using namespace std;

using VI = vector<int>;
using VVI = vector<VI>;

class Solution {
  public:
    VI pointCounts(int n, VVI &intervals) {
        VI result(n,0);
        for(VI inter : intervals)
        {
            for(int i=inter[0]; i<=inter[1]; i++)
            {
                result[i]+=inter[2];
            }
        }
        return result;
    }
};

class Solution2 {
  public:
    VI pointCounts(int n, VVI &intervals) {
        VI result(n, 0);
        
        for (const VI& inter : intervals) {
            int l = inter[0];
            int r = inter[1];
            int count = inter[2];

            result[l] += count;
            if (r + 1 < n) {
                result[r + 1] -= count;
            }
        }

        for (int i = 1; i < n; i++) {
            result[i] += result[i - 1];
        }

        return result;
    }
};


int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    int n;
    cin>>n;
    int x;
    cin>>x;
    VVI interval;
    //cout<<"X and N are taken\n";
    for(int i=0; i<x; i++)
    {
        int l,r,c;
        cin>>l>>r>>c;
        interval.push_back({l,r,c});
    }
    //cout<<"Intervals taken\n";
    Solution s;
    Solution2 s2;
    VI result = s2.pointCounts(n,interval);
    cout<<"Result interval : ";
    for(int r  : result)
        cout<<r<<" ";
    return 0;
}