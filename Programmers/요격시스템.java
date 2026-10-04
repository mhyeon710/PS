
import java.util.Arrays;

class Solution {
    public static int solution(int[][] targets) {
        int N = targets.length;
        Arrays.sort(targets, (a,b) -> {
            if (a[0] == b[0]) return Integer.compare(a[1], b[1]);
            else return Integer.compare(a[0],b[0]);
        });

        int answer = 1;

        int s = targets[0][0], e = targets[0][1];
        for (int i=1; i<N; i++) {
            int ns = targets[i][0], ne = targets[i][1];

            if (ns < e) {
                e = Math.min(e, ne);
            } else {
                e = ne;
                answer++;
            }
        }

        return answer;
    }
}