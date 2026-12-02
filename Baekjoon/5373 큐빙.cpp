#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;


char cube[6][9]; // U: 윗 면, D: 아랫 면, F: 앞 면, B: 뒷 면, L: 왼쪽 면, R: 오른쪽
int ring[6][12][2] = {
    // U
    {
        {3, 2}, {3, 1}, {3, 0},
        {5, 2}, {5, 1}, {5, 0},
        {2, 2}, {2, 1}, {2, 0},
        {4, 2}, {4, 1}, {4, 0}
    },
    // D
    {
        {2, 6}, {2, 7}, {2, 8},
        {5, 6}, {5, 7}, {5, 8},
        {3, 6}, {3, 7}, {3, 8},
        {4, 6}, {4, 7}, {4, 8}
    },
    // F
    {
        {0, 6}, {0, 7}, {0, 8},
        {5, 0}, {5, 3}, {5, 6},
        {1, 2}, {1, 1}, {1, 0},
        {4, 8}, {4, 5}, {4, 2}
    },
    // B
    {
        {0, 2}, {0, 1}, {0, 0},
        {4, 0}, {4, 3}, {4, 6},
        {1, 6}, {1, 7}, {1, 8},
        {5, 8}, {5, 5}, {5, 2}
    },
    // L
    {
        {0, 0}, {0, 3}, {0, 6},
        {2, 0}, {2, 3}, {2, 6},
        {1, 0}, {1, 3}, {1, 6},
        {3, 8}, {3, 5}, {3, 2}
    },
    // R
    {
        {0, 8}, {0, 5}, {0, 2},
        {3, 0}, {3, 3}, {3, 6},
        {1, 8}, {1, 5}, {1, 2},
        {2, 8}, {2, 5}, {2, 2}
    }
};

void rotate(int f) {
    // 1) 면 자체의 9칸을 시계 방향으로 회전
    char old[9];
    for (int j = 0; j < 9; j++) {
        old[j] = cube[f][j];
    }

    for (int j = 0; j < 9; j++) {
        int row = j / 3;
        int col = j % 3;
        cube[f][j] = old[(2 - col) * 3 + row];
    }

    // 2) 옆면 12칸을 시계 방향으로 3칸씩 밀기
    char temp[12];
    for (int i = 0; i < 12; i++) {
        int face = ring[f][i][0];
        int cell = ring[f][i][1];
        temp[i] = cube[face][cell];
    }

    for (int i = 0; i < 12; i++) {
        int next = (i + 3) % 12;
        int face = ring[f][next][0];
        int cell = ring[f][next][1];
        cube[face][cell] = temp[i];
    }
}

int main() {
    fio();
    int T;
    cin >> T;
    char color[6] = {'w', 'y', 'r', 'o', 'g', 'b'};

    vector <int> idx(26);
    idx['U'-'A'] = 0;
    idx['D'-'A'] = 1;
    idx['F'-'A'] = 2;
    idx['B'-'A'] = 3;
    idx['L'-'A'] = 4;
    idx['R'-'A'] = 5;

    while (T--) {
        int N;
        cin >> N;

        for (int i=0; i<6; i++) {
            for (int j=0; j<9; j++) {
                cube[i][j] = color[i];
            }
        }

        for (int i=0; i<N; i++) {
            string s; cin >> s;

            int f = idx[s[0] - 'A'];

            if (s[1] == '+') {
                rotate(f);
            } else {
                rotate(f);
                rotate(f);
                rotate(f);
            }
        }

        for (int j=0; j<9; j++) {
            cout << cube[0][j];
            
            if (j%3 == 2) {
                cout << '\n';
            }
        }
    }
    return 0;
}