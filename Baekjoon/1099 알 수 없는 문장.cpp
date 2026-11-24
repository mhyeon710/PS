#include <iostream>
#include <algorithm>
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

int main() {
    fio();

    string s; cin >> s;
    s = "0" + s;
    int ssize = s.size();

    int N; cin >> N;
    vector <string> v(N);
    for (int i=0; i<N; i++) {
        cin >> v[i];
    }

    int dp[ssize];
    for (int i=0; i<ssize; i++) {
        dp[i] = 100;
    }

    dp[0] = 0;
    for (int i=1; i<ssize; i++) {
        for (string x: v) {
            int xsize = x.size();
            int bi = i - xsize;
            if (bi < 0 || dp[bi] == 100) continue;

            string temp = s.substr(bi+1, xsize);
            string temp2 = x;

            sort(temp.begin(), temp.end());
            sort(temp2.begin(), temp2.end());
            
            if (temp != temp2) continue;

            int diff = 0;
            for (int j=bi+1; j<=i; j++) {
                if (s[j] != x[j-(bi+1)]) diff++;
            }

            dp[i] = min(dp[i], dp[bi] + diff);
        }
    }

    cout << (dp[ssize-1] == 100 ? -1 : dp[ssize-1]);
    return 0;
}