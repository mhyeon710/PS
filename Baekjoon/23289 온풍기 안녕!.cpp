#include <iostream>
#include <algorithm>
#include <array>
#include <cstring>
#include <map>
#include <queue>
#include <set>
#include <utility>
#include <vector>

#define ll long long
#define pii pair<int, int>
#define pll pair<ll, ll>
#define fio() cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int dx[4] = {0, 1, 0, -1};
int dy[4] = {1, 0, -1, 0};
int ddx[4] = {-1, 1, 1, -1};
int ddy[4] = {1, 1, -1, -1};

int main() {
    fio();

    // 0. 입력
    int R, C, K;
    cin >> R >> C >> K;

    int arr[20][20]; // main 온도 측정 배열
    memset(arr, 0, sizeof(arr)); // 0 초기화

    vector <array<int, 3>> heat; // 온풍기 배열
    vector <pii> check; // 조사해야 할 배열
    for (int i=0; i<R; i++) {
        for (int j=0; j<C; j++) {
            int x; cin >> x;

            if (x == 5) check.push_back({i, j});
            else if (x == 1) heat.push_back({i, j, 0});
            else if (x == 2) heat.push_back({i, j, 2});
            else if (x == 3) heat.push_back({i, j, 3});
            else if (x == 4) heat.push_back({i, j, 1});
        }
    }

    bool wall[20][20][4]; // 벽 배열
    memset(wall, 0, sizeof(wall));

    int W; cin >> W;
    for (int i=0; i<W; i++) {
        int x, y, d;
        cin >> x >> y >> d;

        x--; y--; // 0-index

        if (d == 0) { // 반대편에서도 벽이라는 것을 인식할 수 있게
            wall[x][y][3] = 1;
            if (x-1 >= 0) wall[x-1][y][1] = 1;
        } else {
            wall[x][y][0] = 1;
            if (y+1 < C) wall[x][y+1][2] = 1;
        }
    }

    int ans = 0;
    int temp[20][20];
    while (ans <= 100) {
        // 1. 각 온풍기 별로 바람
        // 오른쪽으로 전파될 때, 오른위는 내위와 내 오른쪽 모두 있으면 안됨. 즉, d0 -> if (!d3 || !d0) canMove dd0
        // 오른쪽으로 전파될 때, 오른쪽은 오른쪽이 있으면 안됨. 즉, d0 -> if (!0) canMove d0
        // 오른쪽으로 전파될 때, 오른아래는 내아래와 내 오른쪽 모두 있으면 안됨. 즉, d0 -> if (!d0 || !d1) canMove dd1

        // d1 -> if (!d0 || !d1) canMove dd1
        // d1 -> if (!d1) canMove d1
        // d1 -> if (!d1 || !d2) canMove dd2
        for (auto [x, y, d] : heat) {
            // cout << x << ' ' << y << ' ' << d << endl;
            queue <pii> q;

            memset(temp, 0, sizeof(temp));

            x += dx[d];
            y += dy[d]; // 온풍기 앞에는 벽 없고, 앞에 바람 나오는 칸이 항상 존재

            q.push({x, y});
            temp[x][y] = 5;

            while (!q.empty()) {
                auto [nx, ny] = q.front(); q.pop();

                if (nx + dx[d] < 0 || nx + dx[d] >= R || ny + dy[d] < 0 || ny + dy[d] >= C) continue;
                if (temp[nx][ny] == 1) continue;

                int bd = d==0 ? 3 : d-1;
                int nd = (d+1)%4;

                // bd쪽 대각선
                int tx = nx + ddx[d], ty = ny + ddy[d];
                if (tx >= 0 && tx < R && ty >= 0 && ty < C && !temp[tx][ty]) {
                    if (!wall[nx][ny][bd] && !wall[nx+dx[bd]][ny+dy[bd]][d]) {
                        q.push({tx, ty});
                        temp[tx][ty] = temp[nx][ny]-1;
                    }
                }

                // 정면
                tx = nx + dx[d], ty = ny + dy[d];
                if (!temp[tx][ty] && !wall[nx][ny][d]) {
                    q.push({tx, ty});
                    temp[tx][ty] = temp[nx][ny]-1;
                }

                // nd쪽 대각선
                tx = nx + ddx[nd], ty = ny + ddy[nd];
                if (tx >= 0 && tx < R && ty >= 0 && ty < C && !temp[tx][ty]) {
                    if (!wall[nx][ny][nd] && !wall[nx+dx[nd]][ny+dy[nd]][d]) {
                        q.push({tx, ty});
                        temp[tx][ty] = temp[nx][ny]-1;
                    }
                }
            }

            for (int i=0; i<R; i++) {
                for (int j=0; j<C; j++) {
                    arr[i][j] += temp[i][j];
                }
            }
        }

        // 2. 온도 조절 (temp에 지정하고, 업데이트)
        memset(temp, 0, sizeof(temp));
        for (int i=0; i<R; i++) {
            for (int j=0; j<C; j++) {
                for (int d=0; d<4; d++) {
                    if (wall[i][j][d]) continue;
                    
                    int nx = i + dx[d];
                    int ny = j + dy[d];
                    if (nx < 0 || nx >= R || ny < 0 || ny >= C) continue;
                    
                    int diff = (arr[i][j] - arr[nx][ny]) / 4;
                    temp[i][j] -= diff;
                }
            }
        }

        for (int i=0; i<R; i++) {
            for (int j=0 ; j<C; j++) {
                arr[i][j] += temp[i][j];
            }
        }

        // 3. 온도가 1이상인 가장 바깥쪽 온도 1씩 감소
        for (int i=0; i<R; i++) {
            if (i == 0 || i == R-1) {
                for (int j=0; j<C; j++) {
                    if (arr[i][j]) arr[i][j]--;
                }
                continue;
            }

            if (arr[i][0]) arr[i][0]--;
            if (arr[i][C-1]) arr[i][C-1]--;
        }

        // 4. 초콜릿 먹기
        ans++;

        // 5. 조사 칸의 온도 K 이상인지
        bool br = true;
        for (auto [x, y] : check) {
            if (arr[x][y] < K) {
                br = false;
                break;
            }
        }

        if (br) break;
    }

    cout << ans;
    return 0;
}

// 400 칸의 맵을 최대 200번 (K의 최대인 1000 / 단일 온풍기당 오르는 온도 5) 정도 순회?
// 그러면 온풍기 나올때마다 temp 맵에 할당하고 더하기
// 최악으로 100번정도 한다고 해도 8백만개 순회
// 그냥 충실한 구현일듯