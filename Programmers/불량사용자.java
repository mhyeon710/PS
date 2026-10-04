

import java.util.Arrays;

class Solution {
    public static int N, R, answer;
    public static int[] selected, permutation;
    public static String[] user_array, banned_array;

    public static int solution(String[] user_id, String[] banned_id) {
        N = user_id.length;
        R = banned_id.length;

        user_array = user_id;
        banned_array = banned_id;

        selected = new int[R];
        permutation = new int[R];

        answer = 0;
        select(0, 0);

        return answer;
    }

    public static void select(int size, int last) {
        if (size == R) {
            for (int i=0; i<R; i++) {
                permutation[i] = selected[i];
            }

            while (true) {
                boolean ret = true;
                for (int i=0; i<R; i++) {
                    String user = user_array[permutation[i]];
                    String banned = banned_array[i];

                    int user_len = user.length();
                    int banned_len = banned.length();

                    if (user_len != banned_len) {
                        ret = false;
                        break;
                    }

                    for (int idx = 0; idx<user_len; idx++) {
                        if (banned.charAt(idx) == '*') continue;
                        if (banned.charAt(idx) != user.charAt(idx)) {
                            ret = false;
                            break;
                        }
                    }

                    if (!ret) break;
                }

                if (ret) {
                    answer++;
                    return;
                }

                int idx = -1;
                for (int i=R-2; i>=0; i--) {
                    if (permutation[i] < permutation[i+1]) {
                        idx = i;
                        break;
                    }
                }

                if (idx == -1) break;

                int change = -1;
                for (int i=R-1; i>idx; i--) {
                    if (permutation[idx] < permutation[i]) {
                        change = i;
                        break;
                    }
                }

                int temp = permutation[change];
                permutation[change] = permutation[idx];
                permutation[idx] = temp;

                Arrays.sort(permutation, idx+1, R);
            }

            return;
        }

        for (int i=last; i<N; i++) {
            selected[size] = i;
            select(size+1, i+1);
        }
    }
}