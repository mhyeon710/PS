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
#define MOD 10000003
using namespace std;

int main() {
    fio();

    int a, b;
    cin >> a >> b;
    cout << (a>b ? "flight" : "high speed rail");

    return 0;
}