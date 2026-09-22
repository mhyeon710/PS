import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.util.ArrayDeque;
import java.util.StringTokenizer;

// L = 시간, 각 시간마다 K개의 청소기가 전체 맵 탐색(청소기 이동) -> 각 청소기마다 주변 탐색(청소) -> 전체 맵 돌면서 먼지 축적 -> 전체 맵 돌면서 먼지 확산
// L * (K*N*N + K + N*N + N*N) ~= 50 * (50*30*30 + 50 + 30*30 + 30*30) = 50 * (46850) ~<= 2500000
// 그냥 충실히 구현하기
public class Main {

    public static void main(String args[]) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringBuilder sb = new StringBuilder();
        
        // 변수 선언
        int N, K, L;
        int[] cleaner;
        int[][] map, spreadMap;
        boolean[][] visited, cleanerMap;

        int[] dx = { -1, 0, 0, 1 };
        int[] dy = { 0, -1, 1, 0 };
        int[] cdx = { 0, -1, 0, 1 };
        int[] cdy = { -1, 0, 1, 0 };
        
        // 입력
        StringTokenizer st = new StringTokenizer(br.readLine());
        N = Integer.parseInt(st.nextToken());
        K = Integer.parseInt(st.nextToken());
        L = Integer.parseInt(st.nextToken());
        
        map = new int[N][N];
        for (int i=0; i<N; i++) {
            st = new StringTokenizer(br.readLine());
            for (int j=0; j<N; j++) {
                map[i][j] = Integer.parseInt(st.nextToken());
            }
        }
        
        cleaner = new int[K];
        cleanerMap = new boolean[N][N];
        for (int i=0; i<K; i++) {
            st = new StringTokenizer(br.readLine());
            int x = Integer.parseInt(st.nextToken()) - 1;
            int y = Integer.parseInt(st.nextToken()) - 1;
            cleaner[i] = x*100 + y;
            cleanerMap[x][y] = true;
        }
        
        // 각 시간별 시뮬레이션
        for (int t=0; t<L; t++) {
            // 청소기 이동
            for (int i=0; i<K; i++) {
                visited = new boolean[N][N];
                int x = cleaner[i]/100;
                int y = cleaner[i]%100;
                
                // 현재 칸에 먼지 있음
                if (map[x][y] > 0) continue;
                
                ArrayDeque<int[]> q = new ArrayDeque<>();
                
                q.add(new int[] {x, y, 0});
                visited[x][y] = true;

                int minDist = Integer.MAX_VALUE;
                int bx = -1, by = -1;
                while (!q.isEmpty()) {
                    int[] f = q.poll();
                    for (int d=0; d<4; d++) {
                        int nx = f[0] + dx[d];
                        int ny = f[1] + dy[d];
                        int nDist = f[2];
                        
                        if (nx < 0 || nx >= N || ny < 0 || ny >= N) continue;
                        if (visited[nx][ny]) continue;
                        if (cleanerMap[nx][ny]) continue;
                        if (map[nx][ny] < 0) continue;
                        
                        // 먼지 도착
                        if (map[nx][ny] > 0) {
                            if (minDist > nDist+1) {
                                minDist = nDist+1;
                                bx = nx;
                                by = ny;
                            } else if (minDist == nDist+1) {
                                if (nx < bx || nx == bx && ny < by) {
                                    bx = nx;
                                    by = ny;
                                }
                            }
                        }
                        
                        q.add(new int[] {nx, ny, nDist + 1});
                        visited[nx][ny] = true;
                    }
                }
                
                if (bx == -1) continue;
                
                cleaner[i] = bx*100+by;
                cleanerMap[x][y] = false;
                cleanerMap[bx][by] = true;
            }
            
            // 청소
            for (int i=0; i<K; i++) {
                int x = cleaner[i]/100;
                int y = cleaner[i]%100;
                
                // 청소 방향 탐색
                int maxi = 0;
                int dir = -1;                     // dismiss direction
                for (int dmi=0; dmi<4; dmi++) { // dismiss index
                    int temp = map[x][y];
                    for (int d=0; d<4; d++) {
                        int nx = x + cdx[d];
                        int ny = y + cdy[d];

                        if (d == dmi) continue;
                        if (nx < 0 || nx >= N || ny < 0 || ny >= N) continue;
                        if (map[nx][ny] < 0) continue;
                        
                        temp += Math.min(map[nx][ny], 20);
                    }
                    
                    if (maxi < temp) {
                        maxi = temp;
                        dir = dmi;
                    }
                }
                
                if (dir == -1) continue; // 갱신이 안됨 -> 먼지 없음 -> 무시
                
                // 실제 청소
                map[x][y] = Math.max(0, map[x][y] - 20);
                for (int d=0; d<4; d++) {
                    int nx = x + cdx[d];
                    int ny = y + cdy[d];

                    if (d == dir) continue;
                    if (nx < 0 || nx >= N || ny < 0 || ny >= N) continue;
                    if (map[nx][ny] < 0) continue;
                    
                    map[nx][ny] = Math.max(0, map[nx][ny] - 20);
                }
            }
            
            // 먼지 축적
            for (int i=0; i<N; i++) {
                for (int j=0; j<N; j++) {
                    if (map[i][j] <= 0) continue;
                    map[i][j] += 5;
                }
            }
            
            // 먼지 확산
            spreadMap = new int[N][N];
            for (int i=0; i<N; i++) {
                for (int j=0; j<N; j++) {
                    if (map[i][j] != 0) continue;
                    
                    int suma = 0;

                    for (int d=0; d<4; d++) {
                        int nx = i + dx[d];
                        int ny = j + dy[d];
                        if (nx < 0 || nx >= N || ny < 0 || ny >= N) continue;
                        if (map[nx][ny] < 0) continue;
                        
                        suma += map[nx][ny];
                    }

                    spreadMap[i][j] = suma / 10;
                }
            }
            
            int answer = 0;
            for (int i=0; i<N; i++) {
                for (int j=0; j<N; j++) {
                    map[i][j] += spreadMap[i][j];
                    if (map[i][j] > 0) {
                        answer += map[i][j];
                    }
                }
            }
            
            sb.append(answer).append('\n');
        }
        
        System.out.println(sb);
    }
}