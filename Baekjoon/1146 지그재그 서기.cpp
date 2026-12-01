#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
#define MOD     1000000
using namespace std;

int up[101][101], down[101][101]; // 마지막 사람 순위가 j이고, 각각 직전 사람보다 크거나 작은 경우. 마지막이 각각 올라가고, 내려간다.
int main() {
    fio();
    int N; cin >> N;

    if (N == 1) {
        cout << 1;
        return 0;
    }
    
    up[1][1] = down[1][1] = 1;
    for (int i=2; i<=N; i++) {
        for (int j=1; j<=i; j++) {
            int suma = 0;
            for (int k=1; k<=j-1; k++) {
                suma = (suma + down[i-1][k]) % MOD;
            }
            up[i][j] = suma;

            suma = 0;
            for (int k=j; k<=i-1; k++) {
                suma = (suma + up[i-1][k]) % MOD;
            }
            down[i][j] = suma;
        }
    }

    int ans = 0;
    for (int j=1; j<=N; j++) {
        ans = (ans + up[N][j] + down[N][j]) % MOD;
    }

    cout << ans;
    return 0;
}