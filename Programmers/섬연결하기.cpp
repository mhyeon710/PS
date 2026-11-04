#include <string>
#include <vector>
#include <algorithm>

using namespace std; // template

int p[100];

int find(int u) {
    return u == p[u] ? u : find(p[u]);
}

void Union(int u, int v) {
    // u = find(u);
    // v = find(v);
    p[find(u)] = find(v);
}

// standard mst
int solution(int n, vector<vector<int>> costs) { // ArrayList 2차원 배열
    
    for (int i=0; i<costs.size(); i++) {
        swap(costs[i][0], costs[i][2]); // 스왑 함수. 둘이 값 바꿔줌 
    }
    
    sort(costs.begin(), costs.end()); // 내림차순 정렬. 추가 설명은 "광물 캐기" 문제 참조
    
    for (int i=0; i<n; i++) p[i] = i;
    
    int answer = 0;
    for (auto x : costs) { // auto 에 대한 설명은 "광물 캐기" 문제 참조 
        int w = x[0], u = x[1], v = x[2];
        
        if (find(u) == find(v)) continue;
        
        Union(u, v);
        answer += w;
    }
    
    return answer;
}