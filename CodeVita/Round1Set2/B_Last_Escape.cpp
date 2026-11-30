#include<bits/stdc++.h>
using namespace std;

// Name: Ashfak Alam
//Username : ashfakalam8423
// Problem : B (TCS CODEVITA ROUND 1)

#define vi vector<int>
#define vpi vector<pair<int,int>>
#define PB push_back

#define ll long long

#define FOR(i,s,e) for(int i=s; i<e; i++)

int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);

    int n, m;
    cin >> n >> m;

    vi c(n + 1);
    FOR(i,1,n+1) {
        cin >> c[i];
    }

    vpi original;
    FOR(i, 0, m) {
        int u, v;
        cin >> u >> v;
        original.PB({u, v});
    }

    
    vpi cand;
    FOR(u,  1, n+1) {
        FOR(v, u + 1, n+1) {
            cand.PB({u, v});
        }
    }
    int p = cand.size();

    
    ll minEdge = LLONG_MAX;
    FOR(i, 0, p) {
        ll cost = 1LL * c[cand[i].first] + c[cand[i].second];
        minEdge = min(minEdge, cost);

        //cout<<"MIN EDGE : "<<minEdge<<"\n";
    }

    ll best = LLONG_MAX;

    FOR(k, 0, n) {

        if (best != INT_MAX && 1LL * k * minEdge >= best) {
            break;
        }

        vi idx(k, 0);

        while (true) {

            ll totalCost = 0;
            FOR(i, 0, k) {
                totalCost += c[cand[idx[i]].first] + c[cand[idx[i]].second];
            }

            if (totalCost < best) {

                vpi all = original;
                FOR(i, 0, k) {
                    all.PB(cand[idx[i]]);
                }
                int total = all.size();

                bool safe = true;

                for(int skip = -1; skip < total && safe; skip++) {
                    vector<bool> vis(n + 1, false);
                    vis[1] = true;

                    bool changed = true;
                    while (changed) {
                        changed = false;
                        FOR(e , 0,  total) {
                            if (e == skip) continue;
                            int a = all[e].first;
                            int b = all[e].second;
                            if (vis[a] && !vis[b]) {
                                vis[b] = true;
                                changed = true;
                            }
                            if (vis[b] && !vis[a]) {
                                vis[a] = true;
                                changed = true;
                            }
                        }
                    }

                    FOR(v, 1, n+1) {
                        if (!vis[v]) {
                            safe = false;
                            break;
                        }
                    }
                }

                if (safe) {
                    best = totalCost;
                }
            }

            int pos = k - 1;
            while (pos >= 0 && idx[pos] == p - 1) {
                pos--;
            }
            if (pos < 0) {
                break;
            }
            idx[pos]++;
            for (int j = pos + 1; j < k; j++) {
                idx[j] = idx[pos];
            }
        }
    }

    cout << best;

    return 0;
}