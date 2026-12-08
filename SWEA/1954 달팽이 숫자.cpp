#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int dx[4] = {0, 1, 0, -1};
int dy[4] = {1, 0, -1, 0};

int main() {
    fio();
    int T; cin >> T;
    for (int test=1; test<=T; test++) {
        int N; cin >> N;

        int arr[N][N];
        memset(arr, -1, sizeof(arr));

        int now = 1;
        int x = 0;
        int y = 0;
        int d = 0;

        int nx, ny;
        while (now <= N*N) {
            arr[x][y] = now++;

            nx = x + dx[d];
            ny = y + dy[d];
            if (nx < 0 || nx >= N || ny < 0 || ny >= N || arr[nx][ny] != -1) d = (d+1) % 4;

            x += dx[d];
            y += dy[d];
            // cout << x << ' ' << y << ' ' << now << endl;
        }

        cout << "#" << test << '\n';
        for (int i=0; i<N; i++) {
            for (int j=0; j<N; j++) {
                cout << arr[i][j] << ' ';
            }
            cout << '\n';
        }

        // if (test == 3) break;
    }
    return 0;
}