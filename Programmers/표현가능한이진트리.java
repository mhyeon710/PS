class Solution {
    public static long now, num;
    public static int[] solution(long[] numbers) {
        int N = numbers.length;
        int[] answer = new int[N];

        for (int idx=0; idx<N; idx++) {
            num = numbers[idx];
            now = 0;

            for (long i=2; i<=64; i*=2) {
                if (Math.pow(2, i-1) <= num) continue;
                cur(i/2, i);
                break;
            }

            answer[idx] = (num == now) ? 1 : 0;
        }

        return answer;
    }

    public static void cur(long idx, long len) {
        long bit = 1L << (idx - 1);

        if ((num & bit) == 0) return;

        now |= bit;

        if (len == 2) return;

        cur(idx - len/4, len/2);
        cur(idx + len/4, len/2);
    }
}