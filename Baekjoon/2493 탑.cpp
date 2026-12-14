#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int main() {
    fio();
    int N; cin >> N;

    stack <pii> s;

    for (int i=1; i<=N; i++) {
        int x; cin >> x;
        
        while (!s.empty() && s.top().first < x) s.pop();

        cout << (s.empty() ? 0 : s.top().second) << ' ';
        s.push({x, i});
    }

    return 0;
}