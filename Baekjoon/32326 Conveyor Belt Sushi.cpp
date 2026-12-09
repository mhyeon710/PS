#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int main() {
    fio();
    int R, G, B;
    cin >> R >> G >> B;
    cout << 3 * R + 4 * G + 5 * B;
    return 0;
}