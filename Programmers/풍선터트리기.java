import java.util.Stack;
class Solution {
	public int solution(int[] a) {
		int si = -1;
		int mini = Integer.MAX_VALUE;
		
		for (int i=0; i<a.length; i++) {
			if (mini > a[i]) {
				mini = a[i];
				si = i;
			}
		}
		
		Stack<Integer> right = new Stack<>();
		right.add(a[si]);
		
    for (int i=si+1; i<a.length; i++) {
			while (right.peek() > a[i]) {
				right.pop();
			}
			right.add(a[i]);
		}
		
		Stack<Integer> left = new Stack<>();
		left.add(a[si]);

		for (int i=si-1; i>=0; i--) {
			while (left.peek() > a[i]) {
				left.pop();
			}
			left.add(a[i]);
		}
		
		return right.size() + left.size() - 1;
	}
}

// 디폴트 : 둘 중 더 큰 풍선 삭제
// 최대 한 번 : 더 작은거

// 1 2 3 4 5 16 12 15 13 14
// 그냥 작은 수 기준 양 옆으로 뻗어가면서 스택에 넣기
// top > now => pop & "now" push