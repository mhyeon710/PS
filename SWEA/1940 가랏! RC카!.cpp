#include <iostream>
using namespace std;

int main() {
    cin.tie(0), cout.tie(0);
    ios_base::sync_with_stdio(false);

    int T; cin >> T;

    for (int test=1; test<=T; test++) {
        int ans = 0;
        int vel = 0;

        int N; cin >> N;
        for (int i=0; i<N; i++) {
            int c, extra;

            cin >> c;
            if (c) {
                cin >> extra;

                if (c == 1) vel += extra;
                else if (c == 2) vel = max(0, vel - extra);
            }
            
            ans += vel;
        }

        cout << "#" << test << " " << ans << '\n';
    }
}