#include <string>  // import
#include <vector>  

using ll = long long; // long long(= long, 64bit 숫자)을 ll이라는 단어로 치환시킬 수 있음
using namespace std;  // template. 무시.
ll p5[21], p4[21];

ll prefix(int n, ll x) {
    if (x == 0) return 0;
    if (n == 0) return 1;

    ll block = p5[n-1];
    ll ones = p4[n-1];

    // 현재 위치가 5개 블록 중 몇 번째인지
    ll idx = (x-1) / block;

    // 현재 블록 앞에 있는 완성된 블록들의 1 개수
    ll cnt = idx;
    if (idx > 2) cnt--;

    ll answer = cnt * ones;

    // 3번째 블록은 전부 0
    if (idx == 2) return answer;

    // 현재 블록에서 남은 부분을 재귀적으로 계산
    ll remain = (x-1) % block + 1;
    return answer + prefix(n-1, remain);
}

int solution(int n, long long l, long long r) {
    p5[0] = p4[0] = 1;
    
    for (int i=1; i<n; i++) {
        p5[i] = p5[i-1] * 5;
        p4[i] = p4[i-1] * 4;
    }
    
    return prefix(n, r) - prefix(n, l-1);
}

// 11011 : 4
// 11011 11011 00000 11011 11011 : 16
// 11011 11011 00000 11011 11011 11011 11011 00000 11011 11011 00000 00000 00000 00000 00000 11011 11011 00000 11011 11011 11011 11011 00000 11011 11011
// 11011 11011 00000 11011 11011 11011 11011 00000 : 64
// 1 6
// 0 5 25 125 625 ... 