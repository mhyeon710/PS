#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int main() {
    fio();
    int N, K;
    string s;
    cin >> N >> K >> s;
    
    bool visited[N+1];
    memset(visited, 0, sizeof(visited));

    visited[0] = 1;
    for (int i=0; i<N; i++) {
        if (visited[i] && i+1 < N && s[i+1] == '_') visited[i+1] = 1;
        if (visited[i] && i+K < N && s[i+K] == '_') visited[i+K] = 1;
    }

    cout << (visited[N-1] == true ? "YES" : "NO");
    return 0;
}