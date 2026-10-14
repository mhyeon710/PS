import java.util.*;

class Solution {
    static class Node {
        int x, y, id;
        Node left, right;

        Node(int x, int y, int id) {
            this.x = x;
            this.y = y;
            this.id = id;
        }
    }

    static int[][] answer;
    static int preIdx, postIdx;

    public int[][] solution(int[][] nodeinfo) {
        int N = nodeinfo.length;
        Node[] nodes = new Node[N];

        for (int i = 0; i < N; i++) {
            nodes[i] = new Node(nodeinfo[i][0], nodeinfo[i][1], i + 1);
        }

        // y 내림차순
        Arrays.sort(nodes, (a, b) -> b.y - a.y);

        // 트리 만들기
        Node root = nodes[0];

        for (int i = 1; i < N; i++) {
            Node cur = root;

            while (true) {
                if (nodes[i].x < cur.x) {
                    if (cur.left == null) {
                        cur.left = nodes[i];
                        break;
                    }
                    cur = cur.left;
                } else {
                    if (cur.right == null) {
                        cur.right = nodes[i];
                        break;
                    }
                    cur = cur.right;
                }
            }
        }

        // 순회
        answer = new int[2][N];
        preIdx = postIdx = 0;

        pre(root);
        post(root);

        return answer;
    }

    static void pre(Node n) {
        if (n == null) return;

        answer[0][preIdx++] = n.id;
        pre(n.left);
        pre(n.right);
    }

    static void post(Node n) {
        if (n == null) return;

        post(n.left);
        post(n.right);
        answer[1][postIdx++] = n.id;
    }
}