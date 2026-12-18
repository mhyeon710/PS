#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int dp[100001];
int main() {
    fio();
    int N;
    cin >> N;

    dp[1] = 1;
    dp[2] = 1;
    dp[3] = 2;
    dp[4] = 2;
    dp[5] = 1;
    dp[6] = 2;
    dp[7] = 1;

    for (int i=8; i<=N; i++) {
        dp[i] = 500000;
        dp[i] = min(dp[i], dp[i-1]+1);
        dp[i] = min(dp[i], dp[i-2]+1);
        dp[i] = min(dp[i], dp[i-5]+1);
        dp[i] = min(dp[i], dp[i-7]+1);
    }

    cout << dp[N];
    return 0;
}