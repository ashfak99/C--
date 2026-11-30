#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);

    unordered_map<ll, ll> value;
    ll sum = 0;
    vector<pair<ll, ll>> history;
    vector<size_t> sessions;

    string tok;
    while (cin >> tok) {
        char c = tok[0];

        if (c == 'S') {
            size_t eq = tok.find('=');
            ll k = stoll(tok.substr(1, eq - 1));
            ll v = stoll(tok.substr(eq + 1));

            auto it = value.find(k);
            ll old = (it == value.end()) ? -1 : it->second;
            history.push_back(make_pair(k, old));

            if (old == -1) sum += v;
            else           sum = sum - old + v;
            value[k] = v;
        }
        else if (c == 'G') {
            ll k = stoll(tok.substr(1));
            auto it = value.find(k);
            cout << (it == value.end() ? -1 : it->second) << ' ';
        }
        else if (c == 'T') {
            cout << sum << ' ';
        }
        else if (c == 'B') {
            sessions.push_back(history.size());
        }
        else if (c == 'D') {
            size_t checkpoint = sessions.back();
            sessions.pop_back();
            while (history.size() > checkpoint) {
                ll k = history.back().first;
                ll old = history.back().second;
                history.pop_back();

                if (old == -1) {
                    sum -= value[k];
                    value.erase(k);
                } else {
                    sum = sum - value[k] + old;
                    value[k] = old;
                }
            }
        }
        else if (c == 'K') {
            sessions.pop_back();
        }
    }
    return 0;
}