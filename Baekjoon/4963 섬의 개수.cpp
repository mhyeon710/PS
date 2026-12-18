#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int dx[8] = {0, 1, 0, -1, 1, 1, -1, -1};
int dy[8] = {1, 0, -1, 0, -1, 1, 1, -1};
int main() {
    fio();
    while (1) {
        int W, H;
        cin >> H >> W;

        if (!W && !H) break;
        
        int arr[W][H];
        for (int i=0; i<W; i++) {
            for (int j=0; j<H; j++) {
                cin >> arr[i][j];
            }
        }

        bool visited[W][H];
        memset(visited, 0, sizeof(visited));

        int cnt = 0;
        for (int i=0; i<W; i++) {
            for (int j=0; j<H; j++) {
                if (visited[i][j]) continue;
                if (!arr[i][j]) continue;

                cnt++;

                queue <pii> q;
                q.push({i, j});
                visited[i][j] = 1;

                while (!q.empty()) {
                    auto [x, y] = q.front(); q.pop();

                    for (int d=0; d<8; d++) {
                        int nx = x + dx[d];
                        int ny = y + dy[d];

                        if (nx < 0 || nx >= W || ny < 0 || ny >= H) continue;
                        if (visited[nx][ny]) continue;
                        if (!arr[nx][ny]) continue;

                        q.push({nx, ny});
                        visited[nx][ny] = true;
                    }
                }
            }
        }

        cout << cnt << '\n';
    }

    return 0;
}