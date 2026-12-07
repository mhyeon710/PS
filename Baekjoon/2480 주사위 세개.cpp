#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int main() {
    fio();
    int a, b, c;
    cin >> a >> b >> c;

    if (a == b && b == c) {
        cout << 10000 + a * 1000; 
    } else if (a == b) {
        cout << 1000 + a * 100;
    } else if (a == c) {
        cout << 1000 + a * 100;
    } else if (b == c) {
        cout << 1000 + b * 100;
    } else {
        int x = max(a, max(b, c));
        cout << x * 100;
    }
    
    return 0;
}