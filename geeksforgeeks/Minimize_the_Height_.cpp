#include<bits/stdc++.h>
using namespace std;

using VI = vector<int>;

class Solution {
  public:
    int getMinDiff(VI &arr, int k) {
        int n = arr.size();
        sort(arr.begin(), arr.end());
        int ans = arr[n - 1] - arr[0];

        for (int i = 1; i < n; i++) {
            if (arr[i] - k < 0) continue;

            int low = min(arr[0] + k, arr[i] - k);
            int high = max(arr[n - 1] - k, arr[i - 1] + k);

            ans = min(ans, high - low);
        }

        return ans;
    }
};

int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);

    int n;
    cin>>n;

    VI nums(n);
    for (int i = 0; i < n; i++)
    {
        cin>>nums[i];
    }
    
    int k;
    cin>>k;

    Solution s;
    int result=s.getMinDiff(nums,k);
    cout<<"Result : "<<result;
    return 0;
}