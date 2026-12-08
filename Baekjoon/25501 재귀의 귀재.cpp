#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int main() {
    fio();
    int T;
    cin >> T;

    while (T--) {
        string s;
        cin >> s;

        int cnt = 0;
        bool isP = true;
        for (int i=0; i<s.size()/2; i++) {
            cnt++;
            if (s[i] != s[s.size()-1-i]) {
                isP = false;
                break;
            }
        }

        if (isP) cnt++;

        if (isP) cout << "1 ";
        else cout << "0 ";
        cout << cnt << '\n';
    }

    return 0;
}