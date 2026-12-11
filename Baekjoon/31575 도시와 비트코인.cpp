#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int dx[2] = {0, 1};
int dy[2] = {1, 0};
int main() {
    fio();
    int M, N;
    cin >> M >> N;

    int arr[N][M];
    for (int i=0; i<N; i++) {
        for (int j=0; j<M; j++) {
            cin >> arr[i][j];
        }
    }

    queue <pii> q;
    bool visited[N][M];
    memset(visited, 0, sizeof(visited));

    q.push({0, 0});
    visited[0][0] = 1;

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();

        if (x == N-1 && y == M-1) {
            cout << "Yes";
            return 0;
        }

        for (int d=0; d<2; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];

            if (nx < 0 || nx >= N || ny < 0 || ny >= M) continue;
            if (visited[nx][ny]) continue;
            if (arr[nx][ny] == 0) continue;

            q.push({nx, ny});
            visited[nx][ny] = true;
        }
    }

    cout << "No";
    return 0;
}