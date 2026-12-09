#include <iostream>
#include <cstring>
#include <queue>

#define MAX 52
using namespace std;

struct info {
    int r, c, d;
};
struct cmp {
    bool operator()(info a, info b) {
        if (a.d != b.d) {
            return a.d > b.d;
        }
        if (a.r != b.r) {
            return a.r > b.r;
        }
        return a.c > b.c;
    }
};
int N;
int map[MAX][MAX];
int dr[5] = { 0, -1, 1, 0, 0 };
int dc[5] = { 0, 0, 0, -1, 1 };
info whale;
queue<pair<int, int>> route;

bool boundaryCheck(int r, int c) {
    if (r < 1 || r > N || c < 1 || c > N)
        return false;
    return true;
}
bool findSea() {
    bool move = true;

    int visit[MAX][MAX];
    memset(visit, 0, sizeof(visit));
    visit[whale.r][whale.c] = 1;

    queue<pair<int, int>> q;
    q.push({ whale.r, whale.c });

    while (!q.empty()) {
        int nowr = q.front().first;
        int nowc = q.front().second;
        q.pop();

        for (int d = 1; d <= 4; d++) {
            int nextr = nowr + dr[d];
            int nextc = nowc + dc[d];

            if (!boundaryCheck(nextr, nextc)) continue;
            if (map[nextr][nextc] == 1) continue;
            if (visit[nextr][nextc]) continue;

            visit[nextr][nextc] = visit[nowr][nowc] + 1;
            q.push({ nextr, nextc });
        }
    }

    // 가장 가까운 바다 찾기
    priority_queue<info, vector<info>, cmp> pq;
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            if (visit[i][j] && map[i][j] == 0) {
                pq.push({ i, j, visit[i][j] });
            }
        }
    }

    // 이동할 수 있는 바다 없는 경우
    if (pq.empty()) {
        move = false;
        return move;
    }

    // 이동할 수 있는 바다 있는 경우
    int nextr = pq.top().r;
    int nextc = pq.top().c;
    int dir[4] = { 2, 3, 1, 4 };
    int opdir[4] = { 1, 4, 2, 3 };
    for (int i = 0; i < 4; i++) {
        int prevr = nextr + dr[dir[i]];
        int prevc = nextc + dc[dir[i]];
        if (!boundaryCheck(prevr, prevc)) continue;
        if (visit[nextr][nextc] == visit[prevr][prevc] + 1) {
            whale.r = nextr, whale.c = nextc;
            whale.d = opdir[i];
            break;
        }
    }

    return move;
}
bool findNear() {
    route.push({ whale.r, whale.c });
    map[whale.r][whale.c] = 2;

    int dir[5][4] = { {0, }, {1, 3, 4, 2}, {2, 4, 3, 1}, {3, 2, 1, 4}, {4, 1, 2, 3} };
    int d = whale.d;
    bool move = false;

    for (int i = 0; i < 4; i++) {
        int nextr = whale.r + dr[dir[d][i]];
        int nextc = whale.c + dc[dir[d][i]];

        if (!boundaryCheck(nextr, nextc)) continue;
        if (map[nextr][nextc]) continue;

        whale.r = nextr, whale.c = nextc;
        whale.d = dir[d][i];
        move = true;
        break;
    }
    return move;
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // input
    cin >> N >> whale.r >> whale.c >> whale.d;
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            cin >> map[i][j];
        }
    }

    // simulation
    while (1) {
        if (!findNear()) {
            if (!findSea()) {
                break;
            }
        }
    }

    // output
    while (!route.empty()) {
        cout << route.front().first << " " << route.front().second << "\n";
        route.pop();
    }

    return 0;
}