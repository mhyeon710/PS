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

    int cnt[26];
    memset(cnt, 0, sizeof(cnt));

    for (int i=0; i<N; i++) {
        string s;
        int x;
        cin >> s >> x;

        cnt[s[0]-'A'] += x;
    }

    if (cnt['S'-'A'] == 5 || cnt['B'-'A'] == 5 || cnt['L'-'A'] == 5 || cnt['P'-'A'] == 5) cout << "YES";
    else cout << "NO";

    return 0;
}