#include <bits/stdc++.h>
using namespace std;

// Name: Ashfak Alam
//Username : ashfakalam8423
// Problem : A (TCS CODEVITA ROUND 1)

#define vi vector<int>
#define vs vector<string>

struct Tab {
    vs history;
    int current = 0;
    bool opened = false;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);

    int n;
    cin >> n;

    vector<Tab> tabs(1005);

    vi bandTabStack;

    int ChaluTab = 1;
    int lastID = 1;

    tabs[1].opened = true;
    tabs[1].history.push_back("HOME");

    while (n--) {
        string operato;
        cin >> operato;

        //cout<<"Operato : "<<operato<<"\n";

        if (operato == "VISIT") {
            string x;
            cin >> x;

            //cout<<"X : "<<x<<"\n";
            if (ChaluTab == 0) continue;

            Tab &t = tabs[ChaluTab];

            t.history.resize(t.current + 1);
            t.history.push_back(x);

            t.current++;
        }

        else if (operato == "BACK") {
            int k;
            cin >> k;

            if (ChaluTab == 0) continue;

            Tab &t = tabs[ChaluTab];

            t.current = max(0, t.current - k);
        }

        else if (operato == "FORWARD") {
            int k;
            cin >> k;

            if (ChaluTab == 0) continue;

            Tab &t = tabs[ChaluTab];

            t.current = min(
                t.current + k,
                (int)t.history.size() - 1
            );
        }

        else if (operato == "NEW") {
            string x;
            cin >> x;
            //cout<<"X : "<<x<<"\n";
            lastID++;

            tabs[lastID].history.clear();
            tabs[lastID].history.push_back(x);
            tabs[lastID].current = 0;
            tabs[lastID].opened = true;

            ChaluTab = lastID;
        }

        else if (operato == "SWITCH") {
            int t;
            cin >> t;

            if (t >= 1 && t <= lastID &&
                tabs[t].opened) {
                ChaluTab = t;
            }
        }

        else if (operato == "CLOSE") {
            if (ChaluTab == 0) continue;

            tabs[ChaluTab].opened = false;
            bandTabStack.push_back(ChaluTab);

            ChaluTab = 0;

            for (int i = lastID; i >= 1; i--) {
                if (tabs[i].opened) {
                    ChaluTab = i;
                    break;
                }
            }
        }

        else if (operato == "RESTORE") {
            if (bandTabStack.empty()) continue;

            int id = bandTabStack.back();
            bandTabStack.pop_back();

            tabs[id].opened = true;
            ChaluTab = id;
        }
    }

    if (ChaluTab == 0) {
        cout << "EMPTY";
        return 0;
    }

    int count = 0;

    for (int i = 1; i <= lastID; i++) {
        if (tabs[i].opened) {
            count++;
        }
    }

    cout << count << " " << ChaluTab << "\n";

    bool first = true;

    for (int i = 1; i <= lastID; i++) 
    {
        if (tabs[i].opened) 
        {
            if (!first) cout << " ";

            cout << i;
            first = false;
        }
    }
    return 0;
}
