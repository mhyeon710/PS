//import java.util.Arrays;
//import java.util.PriorityQueue;

//// diff의 최소를 빼고, 현재 상황의 맞게 갱신
//// 갱신하려고 보니 어느 일정한 규칙(각 바위로부터 뒤까지의 거리 or 각 바위의 앞까지의 거리)이든
//// 맨 처음 or 맨 마지막이 애매해짐
//// 그냥 각 바위로부터 뒤에것까지의 거리 + 맨 앞에만 따로 계산하기.
//// 인 줄 알았으나...
//class Solution {
//	public static void main(String[] args)  throws Exception {
//		int sol = solution(25, new int[] {2, 14, 11, 21, 17}, 2);
//		System.out.println(sol);
//		
//	}
//	
//	
//	public static int solution(int distance, int[] rocks, int M) {
//		// diff 구하기 위한 정렬
//		int N = rocks.length;
//		Arrays.sort(rocks);
//
//		// pq, 현재 거리 배열 선언
//		int[] dist = new int[N];
//		PriorityQueue<int[]> pq = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0]));
//
//		// pq에 거리 삽입, 현재 거리 계산
//		int startDist = rocks[0];
//		pq.add(new int[] {startDist, -1});
//		
//		for (int i=0; i<N-1; i++) {
//			dist[i] = rocks[i+1] - rocks[i];
//			pq.add(new int[] {dist[i], i});
//		}
//		
//		dist[N-1] = distance - rocks[N-1];
//		pq.add(new int[] {dist[N-1], N-1});
//		
//		// 최솟값 탐색
//		for (int t=0; t<M; t++) {
//			int[] f = null;
//			int pqDist = 0;
//			int i = 0;
//			
//			// 과거 거리 무시
//			while (true) {
//				// 한번 뽑아보고
//				f = pq.poll();
//				pqDist = f[0];
//				i = f[1];
//				
//				// 그게 시작위치 거리면 시작위치랑 비교
//				if (i == -1 && pqDist != startDist) continue;
//				// 아니면 뒤에까지 거리 비교
//				if (i != -1 && pqDist != dist[i]) continue;
//				
//				// 맞다면 이걸로 진행
//				break;
//			}
//			
//			// 새로운 거리로 넣어주기
//			if (i == -1) {
//				startDist += pqDist;
//				pq.add(new int[] {startDist, -1});
//			} else {
//				dist[i] += dist[i+1];
//				if (i != N-1) {
//					dist[i+1] = -1;
//				}
//				pq.add(new int[] {dist[i], i});
//			}
//		}
//		
//		for (int[] x : pq) {
//			System.out.println(x[0] + " " + x[1]);
//		}
//		System.out.print(startDist + " ");
//		for (int x : dist) {
//			System.out.print(x + " ");
//		}
//		System.out.println();
//		
//		return pq.peek()[0];
//	}
//}
//


// .. 그냥 parametric search
import java.util.Arrays;
class Solution {
	public int solution(int distance, int[] rocks, int n) {
		int l = 0;
		int r = distance;
		
		Arrays.sort(rocks);

		int answer = 0;
		while (l <= r) {
			int m = (l+r) / 2;
			
			int bef = 0;
			int cnt = 0;
			for (int i=0; i<rocks.length; i++) {
				if (rocks[i] - bef < m) {
					cnt++;
					continue;
				}
				bef = rocks[i];
			}
			if (distance - bef < m) cnt++;
			
			if (cnt > n) {
				r = m-1;
			} else {
				l = m+1;
				answer = m;
			}
		}
		
		return answer;
	}
}