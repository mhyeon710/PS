import java.util.Stack;
import java.util.TreeSet;
class Solution {
	public String solution(int n, int k, String[] cmd) {
		
		TreeSet<Integer> arr = new TreeSet<>();
		Stack<Integer> del = new Stack<>();
		for (int i=0; i<n; i++) {
			arr.add(i);
		}

		int now = k;
		for (int i=0; i<cmd.length; i++) {
			char c = cmd[i].charAt(0);
			if (c == 'U') {
				int x = Integer.parseInt(cmd[i].substring(2));
				for (int t=0; t<x; t++) {
					now = arr.lower(now);
				}
			} else if (c == 'D') {
				int x = Integer.parseInt(cmd[i].substring(2));
				for (int t=0; t<x; t++) {
					now = arr.higher(now);
				}
			} else if (c == 'C') {
				arr.remove(now);
				del.add(now);
				if (arr.higher(now) == null) {
					now = arr.lower(now);
				} else {
					now = arr.higher(now);
				}
			} else if (c == 'Z') {
				int top = del.pop();
				arr.add(top);
			}
		}
		
		boolean[] check = new boolean[n];
		for (int x:arr) {
			check[x] = true;
		}
		
    // 잊지 맙시다 stringbuilder 
		StringBuilder sb = new StringBuilder();
		
		for (boolean x:check) {
			sb.append(x ? 'O' : 'X');
		}

		return sb.toString();
	}
}
