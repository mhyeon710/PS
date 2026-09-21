import java.util.HashSet;

class Solution {
	public int solution(int N, int number) {
		if (N == number) return 1;
	
		HashSet<Integer>[] dp = new HashSet[9];
		for (int i=1; i<=8; i++) dp[i] = new HashSet<>();
		
		int base = 0;
		for (int i=1; i<=8; i++) {
			base = base * 10 + N;
			dp[i].add(base);
			
			for (int j=1; j<i; j++) {
				for (int x: dp[j]) {
					for (int y:dp[i-j]) {
						dp[i].add(x+y);
						dp[i].add(x-y);
						dp[i].add(x*y);
						if (y != 0) dp[i].add(x/y);
					}
				}
			}
			
			if (dp[i].contains(number)) return i;
		}

		return -1;
	}
}