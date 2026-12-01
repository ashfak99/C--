#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

struct JOB{
    char id;
    int deadlines;
    float profits;
};

bool comperator(const JOB& a, const JOB& b)
{
    return a.profits>b.profits;
}

int find_max_deadline(vector<JOB>& jobs)
{
    int n=jobs.size();
    int ans=0;
    for(int i=0; i<n; i++)
    {
        if(jobs[i].deadlines > ans)
            ans=jobs[i].deadlines;
    }
    return ans;
}

void Job_Sequenece_Deadline(vector<JOB>& jobs, int& profit, vector<char>& seq)
{
    sort(jobs.begin(), jobs.end(), comperator);

    int maxDeadline = find_max_deadline(jobs);

    vector<int> slot(maxDeadline+1,-1);
    profit=0;
    
    for (int i = 0; i < jobs.size(); i++)
    {
        for(int j=jobs[i].deadlines; j>=1; j--)
        {
            if(slot[j]==-1)
            {
                slot[j]=i;
                profit += jobs[i].profits;
                seq.push_back(jobs[i].id);
                break;
            }
        }
    }
    
}

int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("outout.txt","w",stdout);
    vector<JOB> jobs;
    int n;
    //cout<<"Please enter the number of jobs : ";
    cin>>n;
    for(int i=0; i<n; i++)
    {
        char id;
        int d;
        float p;
        cin>>id>>d>>p;
        jobs.push_back(JOB{id,d,p});
    }
    int profit=0;
    vector<char> seq;
    Job_Sequenece_Deadline(jobs, profit, seq);
    cout<<"Max Profit = "<<profit<<"\n";
    cout<<"Job Sequence : ";
    for(char c : seq)
    {
        cout<<c<<" ";
    }
    return 0;
}