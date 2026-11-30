#include<bits/stdc++.h>
using namespace std;

int solution(int n, vector<pair<string, int>>& player, unordered_map<string,string>& friends, unordered_map<string, string>& rivels, int limit)
{

}

int main(int argc, char const *argv[])
{
    int n;
    cin>>n;

    vector<pair<string,int>> players(n);
    for(int i=0; i<n; i++)
    {
        cin>>players[i].first;
    }
    for (int i = 0; i < n; i++)
    {
        cin>>players[i].second;
    }
    
    int n1;
    cin>>n1;

    unordered_map<string, string> friends;
    friends.reserve(n1*2);

    for(int i=0; i<n1; i++)
    {
        string friend1, friend2;
        cin>>friend1>>friend2;
        friends[friend1]=friend2;
        friends[friend2]=friend1;
    }

    int n2;
    cin>>n2;

    unordered_map<string, string> rivels;
    rivels.reserve(n2*2);
    
    for(int i=0; i<n2; i++)
    {
        string rival1, rival2;
        cin>>rival1>>rival2;
        rivels[rival1]=rival2;
        rivels[rival2]=rival1;
    }

    int limit;
    cin>>limit;
    return 0;
}