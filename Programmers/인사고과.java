import java.util.*;

class Solution {
    public static int solution(int[][] scores) {
        int N = scores.length;
        int minhoA = scores[0][0];
        int minhoB = scores[0][1];
        int minho = scores[0][0] + scores[0][1];

        boolean[] failed = new boolean[N];

        // 내림차순 정렬, 같으면 오름차순
        Arrays.sort(scores, (a, b) -> {
            if (a[0] == b[0]) return Integer.compare(a[1], b[1]);
            else return Integer.compare(-a[0], -b[0]);
        });

        int maxi = -1;
        for (int i=0; i<N; i++) {
            if (scores[i][1] < maxi) {
                if (scores[i][0] == minhoA && scores[i][1] == minhoB) return -1;
                failed[i] = true;
            }
            maxi = Math.max(maxi, scores[i][1]);
        }

        int answer = 0;
        for (int i=0; i<N; i++) {
            if (failed[i]) continue;

            if (minho < scores[i][0] + scores[i][1]) answer++;
        }

        return answer + 1;
    }
}