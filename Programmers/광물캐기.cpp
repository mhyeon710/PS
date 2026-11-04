#include <string>
#include <vector>
#include <algorithm>
#include <array>

using namespace std;

// 그냥 5개씩 묶어서 다이아, 철, 돌 많은 순서대로 내림차순 정렬해서 다이아, 철, 돌 곡갱이 자동으로 할당하면 될듯
int solution(vector<int> picks, vector<string> minerals) {
    int N = min((int)minerals.size(), 5 * (picks[0] + picks[1] + picks[2]));

    vector <array<int, 3>> v;
    for (int i=0; i<N; i+=5) {
        v.push_back({0, 0, 0});
        for (int j=i; j<min(N, i+5); j++) {
            if (minerals[j] == "diamond")   v[i/5][0]++;
            if (minerals[j] == "iron")      v[i/5][1]++;
            if (minerals[j] == "stone")     v[i/5][2]++;
        }
    }

    sort(v.rbegin(), v.rend());

    int answer = 0;
    for (auto x: v) {
        if (picks[0]) { 
            answer += (x[0] + x[1] + x[2]);
            picks[0]--;
        } else if (picks[1]) {
            answer += (5*x[0] + x[1] + x[2]);
            picks[1]--;
        } else if (picks[2]) {
            answer += (25*x[0] + 5*x[1] + x[2]);
            picks[2]--;
        }
    }

    return answer;
}

// ====================================================================================
// 아래 주석으로 된 곳은 코드 부연설명이 포함된 부분
// ====================================================================================
#include <string> // import와 동일
#include <vector>
#include <algorithm>
#include <array>

using namespace std; // 탬플릿. 없으면 틀린다 생각.

int solution(vector<int> picks, vector<string> minerals) { // ArraList<Integer> pick, ArrayList<String> minerals
    int N = min((int)minerals.size(), 5 * (picks[0] + picks[1] + picks[2])); // min 함수는 자바와 동일. Math.min 처럼 안쓰고 그냥 min으로 써야되어서 min 변수를 못 씀.

    vector <array<int, 3>> v; // ArrayList<int[]> v; 대신 내부 int[]가 3개짜리 배열로 정해져있음. 현재는 N/5 + 1개로 초기화 해둠
    for (int i=0; i<N; i+=5) {
        v.push_back({0, 0, 0}); // v.add(new int[] {0, 0, 0}); 과 동일. new int[] 안써도 됨.
        for (int j=i; j<min(N, i+5); j++) { 
            if (minerals[j] == "diamond")   v[i/5][0]++;
            if (minerals[j] == "iron")      v[i/5][1]++;
            if (minerals[j] == "stone")     v[i/5][2]++; // else if 안쓴 이유는 코드가 안이뻐서
        }
    }

    sort(v.rbegin(), v.rend());
    // Collections.sort(v, 대충 역순으로 정렬한다는 람다 펑션); 과 동일.
    // 람다 펑션 안쓰면 기본값으로 처음 값끼리 비교해주고, 첫째 값이 같으면 둘째값끼리 비교해주고, ... 하는 방식으로 자동으로 오름차순 정렬을 해줌.
    // 예를 들어 {0, 1, 2}, {0, 2, 3} 있으면 처음에 0과 0 비교하고 같으니까 1과 2 비교해서 2가 더 크니까 오름차순으로 정렬.
    // 단, rbegin(), rend()는 각각 reverse_begin, reverse_end로 내림차순의 의미. 그러므로 내림차순 정렬이 자동으로 됨.

    int answer = 0;
    for (auto x: v) { // auto : 자동 타입 추론. 개사기 문법. 현재는 int[3].
        if (picks[0]) { // if문에선 == 없이 특정 변수 값이 0이면 false로, 0이 아니면 true 취급
            answer += (x[0] + x[1] + x[2]);
            picks[0]--;
        } else if (picks[1]) {
            answer += (5*x[0] + x[1] + x[2]);
            picks[1]--;
        } else if (picks[2]) {
            answer += (25*x[0] + 5*x[1] + x[2]);
            picks[2]--;
        }
    }

    return answer;
}