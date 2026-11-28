#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int main() {
    fio();
    int N, K;
    cin >> N >> K;

    vector <pii> v;
    for (int i=0; i<N; i++) {
        for (int j=0; j<K; j++) {
            int x; cin >> x;
            v.push_back({x, i});
        }
    }

    sort(v.begin(), v.end());

    vector <int> cnt(N, 0);
    int groups = 0;
    int ans = INT_MAX;

    int l = 0;
    for (int r=0; r<N*K; r++) {
        if (cnt[v[r].second]++ == 0) groups++;

        // 모든 그룹이 들어와 있으면 왼쪽을 최대한 당기기
        while (groups == N) {
            ans = min(ans, v[r].first - v[l].first);
            if (--cnt[v[l].second] == 0) groups--;
            l++;
        }
    }

    cout << ans;
    return 0;
}