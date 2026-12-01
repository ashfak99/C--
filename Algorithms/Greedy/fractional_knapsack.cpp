#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

struct Knapsack
{
    int item;
    float weight;
    float profit;
    float profit_weight;
};

#define VK vector<Knapsack>

bool comperator(const Knapsack& a, const Knapsack& b)
{
    return a.profit_weight>b.profit_weight;
}

void fractional_kanpsack(VK& items, const int knapsackSize, float& profit)
{
    int n = items.size();
    sort(items.begin(), items.end(), comperator);

    profit=0.0f;
    int idx=0;
    int remainingSize=knapsackSize;
    while (remainingSize>0 && idx<n)
    {
       if(items[idx].weight <= remainingSize)
       {
            profit += items[idx].profit;
            remainingSize -= items[idx].weight;
            idx++;
       }
       else if(items[idx].weight>remainingSize && remainingSize != 0)
       {
            float size = (float)remainingSize / items[idx].weight ;
            profit += (items[idx].profit * size);
            remainingSize=0;
            break;
       }
    }
}

int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);

    int n;
    //cout<<"Please enter the number of items: ";
    cin>>n;

    VK items;
    for(int i=0; i<n; i++)
    {
        int id;
        float w,p,pw;
        cin>>id>>w>>p;
        pw=p/w;
        
        items.push_back(Knapsack{id,w,p,pw});
    }

    int knapsack_Size;
    //cout<<"Please enter the size of kanpsack : ";
    cin>>knapsack_Size;

    float profit=0;
    fractional_kanpsack(items,knapsack_Size,profit);
    cout<<"Maximum profit : "<<profit;
    return 0;
}