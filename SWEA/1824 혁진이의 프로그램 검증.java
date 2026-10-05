import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.util.ArrayDeque;
import java.util.StringTokenizer;

public class Solution {

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringBuilder sb = new StringBuilder();
        StringTokenizer st;

        int[] dx = {0, 1, 0, -1};
        int[] dy = {1, 0, -1, 0};

        int T = Integer.parseInt(br.readLine());
        for (int test_case = 1; test_case <= T; test_case++) {
            st = new StringTokenizer(br.readLine());
            int N = Integer.parseInt(st.nextToken());
            int M = Integer.parseInt(st.nextToken());

            char[][] arr = new char[N][M];
            for (int i=0; i<N; i++) {
                String s = br.readLine();
                for (int j=0; j<M; j++) {
                    arr[i][j] = s.charAt(j);
                }
            }

            boolean[][][][] visited = new boolean[N][M][4][16];

            ArrayDeque<int[]> q = new ArrayDeque<>();

            q.add(new int[] {0, 0, 0, 0});
            visited[0][0][0][0] = true;

            boolean answer = false;

            while (!q.isEmpty()) {
                int[] f = q.poll();

                int x = f[0];
                int y = f[1];
                int dir = f[2];
                int mem = f[3];

                char now = arr[x][y];

                // 종료
                if (now == '@') {
                    answer = true;
                    break;
                }

                // 방향 변경
                if (now == '>') dir = 0;
                else if (now == 'v') dir = 1;
                else if (now == '<') dir = 2;
                else if (now == '^') dir = 3;

                // 메모리에 따른 방향 변경
                else if (now == '_') {
                    if (mem == 0) dir = 0;
                    else dir = 2;
                }
                else if (now == '|') {
                    if (mem == 0) dir = 1;
                    else dir = 3;
                }

                // 메모리 변경
                else if (now == '+') {
                    mem++;
                    if (mem == 16) mem = 0;
                }
                else if (now == '-') {
                    mem--;
                    if (mem == -1) mem = 15;
                }

                // 숫자
                else if ('0' <= now && now <= '9') {
                    mem = now - '0';
                }

                // 4방향
                else if (now == '?') {
                    for (int d=0; d<4; d++) {
                        int nx = x + dx[d];
                        int ny = y + dy[d];

                        if (nx < 0) nx = N-1;
                        else if (nx >= N) nx = 0;

                        if (ny < 0) ny = M-1;
                        else if (ny >= M) ny = 0;

                        if (visited[nx][ny][d][mem]) continue;

                        visited[nx][ny][d][mem] = true;
                        q.add(new int[] {nx, ny, d, mem});
                    }
                    continue;
                }

                // 이동
                int nx = x + dx[dir];
                int ny = y + dy[dir];

                if (nx < 0) nx = N - 1;
                else if (nx >= N) nx = 0;

                if (ny < 0) ny = M - 1;
                else if (ny >= M) ny = 0;

                if (visited[nx][ny][dir][mem]) continue;

                visited[nx][ny][dir][mem] = true;
                q.add(new int[]{nx, ny, dir, mem});
            }

            sb.append('#').append(test_case).append(' ').append(answer ? "YES" : "NO").append('\n');
        }

        System.out.println(sb);
    }
}