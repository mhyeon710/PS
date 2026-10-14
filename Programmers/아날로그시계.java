class Solution {
    public int solution(int h1, int m1, int s1, int h2, int m2, int s2) {
        int start = h1*3600 + m1*60 + s1;
        int end = h2*3600 + m2*60 + s2;
        
        int answer = end * 719 / (360 * 120) + end * 59 / 3600 - start * 719 / (360 * 120) - start * 59/3600;
        
        if (start % 3600 == 0) answer++;
        if (start < 12*3600 && 12*3600 <= end) answer--;
        
        return answer;
    }
}