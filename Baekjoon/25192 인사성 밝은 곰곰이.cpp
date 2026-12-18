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

    int cnt = 0;
    for (int i=0; i<N; i++) {
        string name;
        cin >> name;

        if (name == "ENTER") {
            s.clear();
        } else {
            if (s.find(name) == s.end()) {
                s.insert(name);
                cnt++;
            }
        }
    }

    cout << cnt;
    return 0;
}