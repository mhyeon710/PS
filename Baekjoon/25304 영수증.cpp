#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int main() {
    fio();
    int X, N;
    cin >> X >> N;

    int cnt = 0;
    for (int i=0; i<N; i++) {
        int a, b;
        cin >> a >> b;

        cnt += a * b;
    }

    cout << (X == cnt ? "Yes" : "No");
    return 0;
}