#include <iostream>
#include <algorithm>
#include <set>
#include <map>
#include <utility>
#include <queue>
#include <vector>

#define ll long long
#define pii pair<int, int>
#define pll pair<ll, ll>
#define fio() cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int main() {
    fio();

    int N; cin >> N;

    vector <int> v(N);
    for (int i=0; i<N; i++) {
        cin >> v[i];
    }

    int S; cin >> S;

    int si = 0;
    while (S) {
        if (si == N) break;

        int maxi = 0;
        int mi = si;
        for (int i=si; i<min(N, si+1+S); i++) {
            if (maxi < v[i]) {
                mi = i;
                maxi = v[i];
            }
        }

        if (si == mi) {
            si++;
            continue;
        }
            
        for (int i=mi; i>si; i--) {
            swap(v[i], v[i-1]);
        }

        S -= (mi - si);
        si++;

    }

    for (auto x: v) {
        cout << x << ' ';
    }

    return 0;
}