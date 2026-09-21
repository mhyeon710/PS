class Solution {
    public static int N, maxWin, maxDraw, thisWin, thisDraw;
    public static int[] selected, nonSelected, aIdx, aSum, aPrefix, bIdx, answer;
    public static int[][] arr;

    public static int[] solution(int[][] dice) {
        arr = dice;
        N = dice.length;
        selected = new int[N/2];
        nonSelected = new int[N/2];
        maxWin = 0;
        maxDraw = 0;
        answer = new int[N/2];

        perm(-1, 0);

        return answer;
    }

    public static void perm(int last, int size) {
        if (size == N/2) {
            // A와 B의 주사위 결정 완료 (A = sel, B = nonSel)
            for (int i=0, si=0, nsi = 0; i<N; i++) {
                if (si < N/2 && selected[si] == i) {
                    si++;
                    continue;
                }
                nonSelected[nsi++] = i;
            }

            // A의 주사위 전체 순회
            aIdx = new int[N/2];
            aSum = new int[501];

            permA(0);

            // A의 누적합 계산
            aPrefix = new int[501];
            for (int i=1; i<=500; i++) {
                aPrefix[i] = aPrefix[i-1] + aSum[i];
            }

            // B의 주사위 전체 순회
            bIdx = new int[N/2];
            thisWin = 0;
            thisDraw = 0;
            permB(0);

            // 만약 지금 더 많이 이겼으면,
            // 혹은 승수는 같은데, 더 적게 비겼으면
            // 현재 주사위 배열 갱신
            if (thisWin > maxWin || (thisWin == maxWin && thisDraw < maxDraw)) {
                maxWin = thisWin;
                maxDraw = thisDraw;

                for (int i=0; i<N/2; i++) {
                    answer[i] = selected[i] + 1;
                }
                return;
            }

            return;
        }

        for (int i=last+1; i<N; i++) {
            selected[size] = i;
            perm(i, size+1);
        }
    }

    public static void permA(int size) {
        if (size == N/2) {
            int sum = 0;
            for (int i=0; i<N/2; i++) {
                sum += arr[selected[i]][aIdx[i]];
            }
            aSum[sum]++;
            return;
        }

        for (int i=0; i<6; i++) {
            aIdx[size] = i;
            permA(size+1);
        }
    }

    public static void permB(int size) {
        if (size == N/2) {
            int bSum = 0;
            for (int i=0; i<N/2; i++) {
                bSum += arr[nonSelected[i]][bIdx[i]];
            }

            thisDraw += aSum[bSum];
            thisWin += aPrefix[500] - aPrefix[bSum];

            return;
        }

        for (int i=0; i<6; i++) {
            bIdx[size] = i;
            permB(size+1);
        }
    }
}