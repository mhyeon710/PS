class Solution {
public static int N, M, maxCount, maxPrice;
    public static int[] ratio, emo;
    public static int[][] user;
    public static int[] solution(int[][] users, int[] emoticons) {
        N = users.length;
        M = emoticons.length;

        ratio = new int[M];
        emo = emoticons;
        user = users;

        maxCount = 0;
        maxPrice = 0;

        cur(0);
;
        int[] answer = {maxCount, maxPrice};
        System.out.println(maxCount + " " + maxPrice);
        return answer;
    }

    public static void cur(int size) {
        if (size == M) {
            int[] discount = new int[M];

            for (int i=0; i<M; i++) {
                discount[i] = emo[i] * (10-ratio[i]) / 10;
            }

            int nowCount = 0;
            int nowPrice = 0;

            for (int i=0; i<N; i++) {
                int thisSum = 0;
                for (int j=0; j<M; j++) {
                    if (ratio[j] * 10 >= user[i][0]) {
                        thisSum += discount[j];
                    }
                }

                if (thisSum >= user[i][1]) {
                    nowCount++;
                } else {
                    nowPrice += thisSum;
                }
            }

            if (nowCount > maxCount) {
                maxCount = nowCount;
                maxPrice = nowPrice;
            } else if (nowCount == maxCount && nowPrice > maxPrice) {
                maxPrice = nowPrice;
            }

            return;
        }

        for (int i=1; i<=4; i++) {
            ratio[size] = i;
            cur(size+1);
        }
    }
}