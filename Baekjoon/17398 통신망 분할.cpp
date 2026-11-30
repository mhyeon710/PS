#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int p[100001], len[100001];

int find(int x) {
    return p[x] == x ? x : p[x] = find(p[x]);
}

ll Union(int u, int v) {
    u = find(u);
    v = find(v);

    if (u == v) return 0;

    ll cost = (ll) len[u] * len[v];
    if (len[u] < len[v]) swap(u, v);

    p[v] = u;
    len[u] += len[v];
    return cost;
}

int main() {
    fio();
    int N, M, Q;
    cin >> N >> M >> Q;

    vector <pii> v(M+1);
    vector <int> del(Q);
    vector <bool> removed(M+1);

    for (int i=1; i<=M; i++) {
        cin >> v[i].first >> v[i].second;
    }

    for (int i=0; i<Q; i++) {
        cin >> del[i];
        removed[del[i]] = true;
    }

    for (int i=1; i<=N; i++) {
        p[i] = i;
        len[i] = 1;
    }

    for (int i=1; i<=M; i++) {
        if (!removed[i]) {
            Union(v[i].first , v[i].second);
        }
    }

    ll ans = 0;
    for (int i=Q-1; i>=0; i--) {
        ans += Union(v[del[i]].first, v[del[i]].second);
    }

    cout << ans;
    return 0;
}