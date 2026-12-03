#include <bits/stdc++.h>
#define ll      long long
#define pii     pair<int, int>
#define pll     pair<ll, ll>
#define fio()   cin.tie(0), cout.tie(0), ios_base::sync_with_stdio(false)
using namespace std;

int main() {
    fio();
    ll N;
    cin >> N;

    // int cnt = 0;
    ll ans = N;
    for (ll i=1; i<=N-1;) {
        ll q = (N-1) / i;
        ll l = (N-1) / q;

        ans += q * (l - i + 1);
        i = l+1;
    }

    cout << ans;
    return 0;
}