#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int main() {
    fio();
    int N;
    cin >> N;
    
    int a = 1, b = 1;
    for (int i=2; i<=N; i++) {
        int c = (a+b) % 10;
        a = b;
        b = c;
    }

    cout << b;
    return 0;
}