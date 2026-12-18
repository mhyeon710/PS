#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int main() {
    fio();
    int N;
    cin >> N;
    
    int flag, score, time, ans = 0;

    stack <pii> s;
    for (int i=0; i<N; i++) {
        cin >> flag;

        if (flag == 1) {
            cin >> score >> time;
        } else {
            if (s.empty()) continue;

            pii f = s.top();
            score = f.first;
            time = f.second;

            s.pop();
        }

        if (time == 1) {
            ans += score;
            continue;
        }

        s.push({score, time-1});
    }

    cout << ans;
    return 0;
}