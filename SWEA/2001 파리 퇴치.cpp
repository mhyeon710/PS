#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int main() {
    fio();
    int T; cin >> T;

    for (int test=1; test<=T; test++) {
        int N, M;
        cin >> N >> M;

        int arr[N][N];
        for (int i=0; i<N; i++) {
            for (int j=0; j<N; j++) {
                cin >> arr[i][j];
            }
        }

        int ans = 0;
        for (int i=0; i<N-M+1; i++) {
            for (int j=0; j<N-M+1; j++) {
                int cnt = 0;
                for (int a=i; a<i+M; a++) {
                    for (int b=j; b<j+M; b++) {
                        cnt += arr[a][b];
                    }
                }
                ans = max(ans, cnt);
            }
        }

        cout << "#" << test << " " << ans << '\n';
    }
    return 0;
}