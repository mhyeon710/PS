#include <iostream>
#include <algorithm>
#include <cstring>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <utility>
#include <vector>

#define ll long long
#define pii pair<int, int>
#define pll pair<ll, ll>
#define fio() cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int main() {
    fio();

    int N; cin >> N;

    int ans = 0;

    stack <int> s;
    for (int i=0; i<N; i++) {
        int x, y;
        cin >> x >> y;

        if (s.empty()) {
            s.push(y);
        } else {
            if (s.top() < y) {
                s.push(y);
            } else {
                while (!s.empty() && s.top() > y) {
                    s.pop();
                    ans++;
                }

                if (!s.empty() && s.top() == y) continue;
                s.push(y);
            }
        }
    }

    while (!s.empty() && s.top() != 0) {
        ans++;
        s.pop();
    }

    cout << ans;
    return 0;
}