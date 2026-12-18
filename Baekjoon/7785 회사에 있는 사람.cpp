#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int main() {
    fio();
    int N; cin >> N;

    set <string> s;
    for (int i=0; i<N; i++) {
        string name, status;
        cin >> name >> status;

        if (status == "enter") {
            s.insert(name);
        } else {
            if (s.find(name) != s.end()) {
                s.erase(name);
            }
        }
    }

    for (auto it=s.rbegin(); it != s.rend(); it++) {
        cout << *it << '\n';
    }
    return 0;
}