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
    
    int X, Y, Z, P;
    cin >> X >> Y >> Z >> P;

    vector <int> a(X), b(Y), c(Z);
    for (int i=0; i<X; i++) cin >> a[i]; 
    for (int i=0; i<Y; i++) cin >> b[i]; 
    for (int i=0; i<Z; i++) cin >> c[i]; 

    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    sort(c.begin(), c.end());

    int maxi = 0;
    for (int ax : a) {

        // a+b+c[0]과 a+b+c[Z-1]의 정 가운데가 P에 오게하는 b가 최선
        int target = P - ax - (c[0] + c[Z-1]) / 2;
        auto it = lower_bound(b.begin(), b.end(), target);

        int resb = 1e9;
        // target 이상 중 가장 작은 b
        if (it != b.end()) {
            int score = max(abs(ax + *it + c[0] - P), abs(ax + *it + c[Z-1] - P));
            resb = min(resb, score);
        }

        // target 미만 중 가장 큰 b
        if (it != b.begin()) {
            int score = max(abs(ax + *prev(it) + c[0] - P), abs(ax + *prev(it) + c[Z-1] - P));
            resb = min(resb, score);
        }
        
        maxi = max(maxi, resb);
    }

    cout << maxi;
    return 0;
}

// A + B + C의 값에서 A, C는 최대한 P에서 멀어져야하고, B는 최대한 P에서 가까워지게 선택

// 뭔가 A는 A1, AX(정렬된) 둘 중 하나를 선택하고
// 거기에 맞춰서 전체 B를 돌리면서, C는 자동으로 선택될거 같은 느낌?

// B를 돌면서 C는 양끝으로 찾으면 될거 같음. 그러면 A1, AX, C1, CZ 이렇게 4개 돌리고, B는 쭉 돌리면 되는거 아닌가?    1 10 11 20

// (A+B=)T + C 에서 P랑 가장 멀어지려면 C는 가장 작은거 아니면 가장 큰거

// A는 양 끝, B는 전체, C는 가장 큰거 아니면 가장 작은거.

// A는 일단 B, C를 보고 싶음.
// B는 A가 결정되었으니, 거기서 가장 작은것을 고르고 싶음. 근데 C를 보고 싶음.
// C는 A, B가 결정되었으니 일단 여기서 가장 크고 작은 것을 고를 수 밖에 없음.
// 그러니까 C는 A,B 가 결정된 상태에서 C는 가장 작거나 큰 것 중에서 abs가 더 큰 것