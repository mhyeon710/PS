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

    int N, K, D;
    cin >> N >> K >> D;

    vector<pii> student(N);
    vector<vector<int>> algo(N);
    for (int i=0; i<N; i++) {
        int M, d;
        cin >> M >> d;

        student[i]= {d, i};

        algo[i].resize(M);
        for (int j=0; j<M; j++) {
            cin >> algo[i][j];
        }
    }

    sort(student.begin(), student.end());

    int l = 0;
    int maxi = 0;
    vector<int> cnt(K+1);
    
    for (int r=0; r<N; r++) {
        while (student[r].first - student[l].first > D) {
            int li = student[l].second;
            for (auto x : algo[li]) {
                cnt[x]--;
            }
            l++;
        }

        int ri = student[r].second;
        for (auto x: algo[ri]) {
            cnt[x]++;
        }

        int all = 0;
        int knows = 0;
        for (int i=1; i<=K; i++) {
            if (cnt[i] == r-l+1) all++;
            if (cnt[i] > 0) knows++;
        }

        maxi = max(maxi, (knows-all)*(r-l+1));
    }

    cout << maxi;
    return 0;
}

// 효율성을 따질 때, 각 학생이 아는 알고리즘을 int 하나로 표현(비트로 표현) 그렇게되면,
// 그룹 내의 학생들이 아는 모든 알고리즘 수 = |
// 그룹 내의 모든 학생들이 아는 알고리즘 수 = &

// 현재 실력 + D까지의 사람을 lower_bound(upper_bound?)를 사용해서 한번에 찾고,
// 그 내부 안에서 효용성의 최대를 어떻게 구하는지?

// 즉, N이 10만일때, K 30이고, d는 전부 같은 상황 이라면, 이 안에서 어떻게 최대 E를 찾아낼것인가?

// K는 최대 30이라는 사실에 집중. | 이나 &를 할때 어떤 변화가 있나?

// 사람이 추가되어도, E는 줄어들지 않음. |는 추가되면 늘어나거나 같고, &는 추가되면 줄어들거나 같음.

// 즉, D이하인 사람 전부 넣으면 됨

// 투포인터로 돌리거나, 누적합으로 upper_bound 찾아서 D이하인 최대 길이 그룹을 전부 봐봅시다.