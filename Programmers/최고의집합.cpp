#include <string> // import와 동일
#include <vector>

using namespace std; // 걍 탬플릿 이거 안쓰면 틀린다 생각하면 됨.

vector<int> solution(int n, int s) {
    vector<int> answer; // ArrayList<Integer> answer;
    
    if (n > s) {
        answer.push_back(-1); // answer.add(-1);
        return answer;
    }
    
    int div = s/n;
    int mod = s%n;
    
    for (int i=0; i<n; i++) answer.push_back(div);
    
    int end = answer.size()-1;
    for (int i=end; i>end-mod; i--) answer[i]++;
    
    return answer;
}

// n = 3, s = 8
// 6 1 1 / 5 2 1 / 4 3 1 / 4 2 2 / 3 3 2

// n = 3, s = 9
// 7 1 1 / 6 2 1 / 5 3 1 / 5 2 2 / 4 4 1 / 4 3 2 / 3 3 3

// n = 5, s = 23
// 4 4 4 5 6 = 16 * 24 * 5
// 4 4 5 5 5 = 16 * 25 * 5

// 걍 {s/n}로 n개 채우고 mod 만큼 1씩 더해주면 되는거 아닌가