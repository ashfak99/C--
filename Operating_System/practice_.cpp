#include<bits/stdc++.h>
using namespace std;

class Process
{
 public:
    string processId;
    int arrivalTime, burstTime, CompletionTime, turnAroundTime, waitingTime;
    
    Process(string pid, int at, int bt)
    {
        processId=pid;
        arrivalTime=at;
        burstTime=bt;
    }
};

class PreemptiveProcess : public Process{
 public:
    int remainingTime;
    int firstArrivalTime;
    int responseTime;

    PreemptiveProcess(string pid, int at, int bt):
    Process(pid,at,bt)
    {
        remainingTime=bt;
        firstArrivalTime=-1;
    }
};

#define VP vector<Process>
#define VPP vector<PreemptiveProcess>

bool cmpAT(const Process& p1, const Process& p2)
{
    if(p1.arrivalTime==p2.arrivalTime)
        return p1.burstTime<p2.burstTime;
    return p1.arrivalTime<p2.arrivalTime;
}

struct comparatorBurstTime{
    bool operator()(const Process* p1, const Process* p2) const{
        if(p1->burstTime==p2->burstTime)
            return p1->arrivalTime > p2->arrivalTime;
        return p1->burstTime > p2->burstTime;
    }
};

bool cmpATPre(const PreemptiveProcess& p1, const PreemptiveProcess& p2)
{
    if(p1.arrivalTime==p2.arrivalTime)
        return p1.burstTime<p2.burstTime;
    return p1.arrivalTime<p2.arrivalTime;
}

struct comparatorRemainningTime{
    bool operator()(const PreemptiveProcess* p1, const PreemptiveProcess* p2) const{
        if(p1->remainingTime==p2->remainingTime)
            return p1->arrivalTime>p2->arrivalTime;
        return p1->remainingTime>p2->remainingTime;
    }
};

bool cmpCT(const Process& p1, const Process& p2)
{
    return p1.CompletionTime<p2.CompletionTime;
}

bool cmpCTPre(const PreemptiveProcess& p1, const PreemptiveProcess& p2)
{
    return p1.CompletionTime<p2.CompletionTime;
}

VP fcfc(VP temp)
{
    VP processes=temp;
    int n=temp.size();

    sort(processes.begin(), processes.end(), cmpAT);

    processes[0].CompletionTime = processes[0].arrivalTime + processes[0].burstTime;
    processes[0].turnAroundTime = processes[0].CompletionTime-processes[0].arrivalTime;
    processes[0].waitingTime = processes[0].turnAroundTime-processes[0].burstTime;

    for(int i=1; i<n; i++)
    {
        processes[i].CompletionTime=processes[i-1].CompletionTime+processes[i].burstTime;
        processes[i].turnAroundTime=processes[i].CompletionTime-processes[i].arrivalTime;
        processes[i].waitingTime = processes[i].turnAroundTime-processes[i].burstTime;
    }

    return processes;
}

VP sjf(VP temp)
{
    VP processes = temp;

    int n=processes.size();
    sort(processes.begin(), processes.end(), cmpAT);
    priority_queue<Process*, vector<Process*>, comparatorBurstTime> pq;

    int i=0, cpuTime=0, completed=0;

    while(completed<n)
    {
        while(i<n && processes[i].arrivalTime<=cpuTime)
        {
            pq.push(&processes[i]);
            i++;
        }

        if(pq.empty())
        {
            cpuTime = processes[i].arrivalTime;
            continue;
        }

        Process* p = pq.top();
        pq.pop();
        cpuTime+=p->burstTime;

        p->CompletionTime=cpuTime;
        p->turnAroundTime=p->CompletionTime-p->arrivalTime;
        p->waitingTime=p->turnAroundTime-p->burstTime;
        completed++;
    }
    return processes;
}

VPP srtf(VPP temp)
{
    VPP processes=temp;
    int n=processes.size();

    sort(processes.begin(), processes.end(), cmpATPre);

    priority_queue<PreemptiveProcess*, vector<PreemptiveProcess*>, comparatorRemainningTime> pq;
    
    int i=0, cpuTime=0, completed=0;

    while (completed<n)
    {
        while (i<n && processes[i].arrivalTime<=cpuTime)
        {
            pq.push(&processes[i]);
            i++;
        }

        if(pq.empty())
        {
            cpuTime=processes[i].arrivalTime;
            continue;
        }

        PreemptiveProcess* p = pq.top();

        if(p->firstArrivalTime==-1)
            p->firstArrivalTime=cpuTime;

        cpuTime+=1;

        p->remainingTime-=1;
        if(p->remainingTime==0)
        {
            pq.pop();
            p->CompletionTime=cpuTime;
            p->turnAroundTime=p->CompletionTime-p->arrivalTime;
            p->waitingTime=p->turnAroundTime-p->burstTime;
            p->responseTime=p->firstArrivalTime-p->arrivalTime;
            completed++;
        }
    }
    return processes;
}

VPP rr(VPP temp, int qtime)
{
    VPP processes = temp;
    int n=processes.size();

    sort(processes.begin(), processes.end(), cmpATPre);

    queue<PreemptiveProcess*> cq;
    int i=0, completed=0, cpuTime=0;

    while(completed<n)
    {
        while( i<n && processes[i].arrivalTime<=cpuTime)
        {
            cq.push(&processes[i]);
            i++;
        }

        if(cq.empty())
        {
            cpuTime+=processes[i].arrivalTime;
            continue;
        }
        PreemptiveProcess* p = cq.front();
        cq.pop();

        if(p->remainingTime==-1)
            p->remainingTime=cpuTime;

        int time = min(p->remainingTime,qtime);

        cpuTime+=time;
        p->remainingTime-=time;

        if(p->remainingTime==0)
        {
            p->CompletionTime=cpuTime;
            p->turnAroundTime=p->CompletionTime-p->arrivalTime;
            p->waitingTime=p->turnAroundTime-p->burstTime;
            p->responseTime=p->arrivalTime-p->firstArrivalTime;
            completed++;
        }
        else{
            cq.push(p);
        }
    }
    return processes;
}

void printProcess(string name, VP processes)
{
    cout<<name<<endl;
    int n = processes.size();
    float avgWt=0, avgTat=0;
    for(Process p : processes)
    {
        avgWt+=p.waitingTime;
        avgTat+=p.turnAroundTime;
    }
    avgWt/=n;
    avgTat/=n;

    cout<<"Pid\tAT\tBT\tCT\tTAT\tWT\n";
    for(Process p : processes)
        cout<<p.processId<<"\t"<<p.arrivalTime<<"\t"<<p.burstTime<<"\t"<<p.CompletionTime<<"\t"<<p.turnAroundTime<<"\t"<<p.waitingTime<<"\n";
    
    cout<<"Avg wt : "<<avgWt<<"\n";
    cout<<"Avg TAT : "<<avgTat<<"\n";
}

void printProcessPreemptive(string name, VPP processes)
{
    cout<<name<<endl;
    int n = processes.size();
    float avgWt=0, avgTat=0, avgRT=0;
    for(PreemptiveProcess p : processes)
    {
        avgWt+=p.waitingTime;
        avgTat+=p.turnAroundTime;
        avgRT+=p.responseTime;
    }
    avgWt/=n;
    avgTat/=n;
    avgRT/=n;

    cout<<"Pid\tAT\tBT\tCT\tTAT\tWT\tRT\n";
    for(PreemptiveProcess p : processes)
        cout<<p.processId<<"\t"<<p.arrivalTime<<"\t"<<p.burstTime<<"\t"<<p.CompletionTime<<"\t"<<p.turnAroundTime<<"\t"<<p.waitingTime<<"\t"<<p.responseTime<<"\n";
    
    cout<<"Avg wt : "<<avgWt<<"\n";
    cout<<"Avg TAT : "<<avgTat<<"\n";
    cout<<"Avg RT : "<<avgRT<<"\n";
}

int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    int n;
    //cout<<"Please enter the number of process : ";
    cin>>n;

    VP processes;
    VPP preemptiveProcesses;
    for (int i = 0; i<n; i++)
    {
        string pid;
        int at,bt;
        //cout<<"Please enter the pid, at, bt : ";
        cin>>pid>>at>>bt;
        processes.push_back(Process(pid,at,bt));
    }

    for(Process p:processes)
        preemptiveProcesses.emplace_back(PreemptiveProcess(p.processId,p.arrivalTime,p.burstTime));
    VP fcfcResult = fcfc(processes);
    printProcess("First Come First Serve",fcfcResult);

    cout<<"\n\n";
    VP sjfResult = sjf(processes);
    sort(sjfResult.begin(), sjfResult.end(), cmpCT);
    printProcess("Shortest Job First",sjfResult);

    cout<<"\n\n";
    VPP srtfResult = srtf(preemptiveProcesses);
    sort(srtfResult.begin(), srtfResult.end(), cmpCTPre);
    printProcessPreemptive("Shortest Remaining Time First",srtfResult);

    cout<<"\n\n";
    VPP rrResult = rr(preemptiveProcesses,2);
    sort(rrResult.begin(), rrResult.end(), cmpCTPre);
    printProcessPreemptive("Round Robin", rrResult);
    return 0;
}