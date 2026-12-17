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

    vector <pii> v(N);
    for (int i=0; i<N; i++) {
        cin >> v[i].first >> v[i].second;
    }

    vector <int> dp(N+1);
    for (int i=0; i<N; i++) {
        auto [t, p] = v[i];

        dp[i+1] = max(dp[i+1], dp[i]);

        if (i + t <= N) {
            dp[i+t] = max(dp[i+t], dp[i] + p);
        }
    }

    cout << dp[N];
    return 0;
}