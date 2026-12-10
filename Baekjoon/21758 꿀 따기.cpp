#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int main() {
    fio();
    int N; cin >> N;

    vector <int> v(N);
    for (int i=0; i<N; i++) {
        cin >> v[i];
    }

    int ans = 0;

    // 꿀통 맨 왼쪽
    int ls[N+1];
    
    ls[0] = 0;
    for (int i=0; i<N; i++) {
        ls[i+1] = ls[i] + v[i];
    }

    for (int i=1; i<N-1; i++) {
        ans = max(ans, ls[N-1] - v[i] + ls[i]);
    }

    // 꿀통 맨 오른쪽
    int rs[N+1];

    rs[0] = 0;
    for (int i=0; i<N; i++) {
        rs[i+1] = rs[i] + v[N-1-i];
    }

    for (int i=N-2; i>=1; i--) {
        ans = max(ans, rs[N-1] - v[i] + rs[N-1-i]);
    }

    // 꿀통 가운데
    for (int i=1; i<N-1; i++) {
        ans = max(ans, ls[i+1] + rs[N-i] - v[0] - v[N-1]);
    }

    cout << ans;
    return 0;
}