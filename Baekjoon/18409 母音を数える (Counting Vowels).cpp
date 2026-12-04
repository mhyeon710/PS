#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int main() {
    fio();
    int N;
    string s;
    cin >> N >> s;

    int cnt = 0;
    for (auto c:s) {
        if (c == 'a' || c == 'e' ||c == 'i' ||c == 'o' || c == 'u') cnt++;
    }

    cout << cnt;
    return 0;
}