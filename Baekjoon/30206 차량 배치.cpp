#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
#define MOD     1000000007
using namespace std;

int main() {
    fio();
    int N, M;
    cin >> N >> M;

    vector <int> g[N+1];
    for (int i=0; i<M; i++) {
        int u, v;
        cin >> u >> v;

        g[u].push_back(v);
        g[v].push_back(u);
    }

    int cnt[N+1], num[N+1];
    memset(cnt, 0, sizeof(cnt));
    memset(num, 0, sizeof(num));

    queue<int> q;
    q.push(1);
    cnt[1] = 1;
    num[1]++;
    
    while (!q.empty()) {
        int f = q.front();
        q.pop();

        for (auto x: g[f]) {
            if (cnt[x]) continue;

            cnt[x] = cnt[f] + 1;
            num[cnt[x]]++;
            q.push(x);
        }
    }

    ll ans = 1;
    for (int i=1; i<=N; i++) {
        ans = ans * (num[i] + 1) % MOD;
    }

    cout << (ans - 1 + MOD) % MOD;
    return 0;
}