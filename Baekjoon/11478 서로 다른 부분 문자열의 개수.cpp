#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int main() {
    fio();
    string str;
    cin >> str;
    
    int N = str.size();
    set <string> s;

    for (int i=0; i<N; i++) {
        for (int j=1; (i+j)<=N; j++) {
            s.insert(str.substr(i, j));
        }
    }

    cout << s.size();
    return 0;
}