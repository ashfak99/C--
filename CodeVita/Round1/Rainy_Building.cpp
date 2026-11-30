#include<bits/stdc++.h>
using namespace std;

// Name: Ashfak Alam
//Username : ashfakalam8423
// Problem : B (TCS CODEVITA ROUND 1)


#define vvi vector<vector<int>>
#define vi vector<int>

#define For(i,s,n) for(int i=s; i<n; i++)

void professorTransition(int p, int m, vvi& transition, vvi& departure, vvi& arrival)
{
    For(i,0,p)
    {
        int previousBuilding = 0;
        For(j,0,m)
        {
            int building=transition[i][j];

            if(building==0)
                continue;
            
            if(previousBuilding!=0)
            {
                int start = previousBuilding;
                int end = building;
                int movement = j-1;

                if(start != end)
                {
                    //cout << "Professor: " << i + 1<< " Source: " << start<< " Destination: " << end<< " Transition: " << movement << '\n';
                    //cout << "Before: " << departure[start][movement] << '\n';
                    departure[start][movement]++;
                    arrival[end][movement]++;
                    //cout << "After: " << departure[start][movement] << '\n';
                }
            }
            previousBuilding=building;
        }
    }
}

void printAray(vvi& ar)
{
    int row=ar.size();
    int col = ar[0].size();

    For(i,0,row)
    {
        For(j,0,col)
        {
            cout<<ar[i][j]<<" ";
        }
        cout<<"\n";
    }
}

int totalUmbrellas(int n, int m, vvi& departure, vvi& arrival)
{
    int ans=0;
    For(b,1,n+1)
    {
        int currentGoing=0;
        int previusAAying=0;
        int zaroorat = 0;

        For(j,0,m-1)
        {
            currentGoing += departure[b][j];
            int required = currentGoing-previusAAying;
            zaroorat=max(zaroorat,required);
            previusAAying += arrival[b][j];
        }
        ans += zaroorat;
    }
    return ans;
}

int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    //freopen("input.txt","r",stdin);
    //freopen("output.txt","w",stdout);

    int n, p, m;
    cin>>n>>p>>m;

    vvi period(p, vi(m));

    vvi departure(n+1, vi(m-1,0));
    vvi arrivals(n+1, vi(m-1,0));

    For(i,0,p)
    {
        For(j,0,m)
        {
            cin>>period[i][j];
        }
    }

    professorTransition(p,m,period,departure,arrivals);

    //cout<<"Departure : \n";
    //printAray(departure);
    //cout<<"\n\nArrival : \n";
    //printAray(arrivals);

    //cout<<"Itne umberellaas zaroorat hai samjhe : ";
    cout<<totalUmbrellas(n,m,departure,arrivals);

    return 0;
}