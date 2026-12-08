#include <iostream>
#include <cstring>
#include <queue>
#include <stack>
using namespace std;

struct tinfo {
    int r, c;
    bool dead = false;
    int t = -1;
};
struct vinfo {
    int r, c, p;
    int magma = 0;
    bool explosion = false;
};

int N, M, K;
tinfo turtles[11];
vinfo volcanoes[11];
int map[21][21];
int heat[21][21];
int dr[4] = { 0, 1, 0, -1 };
int dc[4] = { 1, 0, -1, 0 };

bool boundaryCheck(int r, int c) {
    if (r < 0 || r >= N || c < 0 || c >= N)
        return false;
    return true;
}
void environInit() {
    memset(heat, 0, sizeof(heat));
    for (int i = 1; i <= K; i++) {
        if (volcanoes[i].explosion) {
            volcanoes[i].magma = 0;
            volcanoes[i].explosion = false;
        }
    }
}
void fossilization() {
    for (int i = 1; i <= M; i++) {
        if (turtles[i].r == N - 1 && turtles[i].c == N - 1) continue;
        if (turtles[i].dead) continue;
        if (heat[turtles[i].r][turtles[i].c] < 20) continue;
        turtles[i].dead = true;
        map[turtles[i].r][turtles[i].c] = 3;
    }
}
void heatSpread(int i) {
    heat[volcanoes[i].r][volcanoes[i].c] += volcanoes[i].p;

    for (int d = 0; d < 4; d++) {
        int h = volcanoes[i].p;
        int nowr = volcanoes[i].r;
        int nowc = volcanoes[i].c;
        while (1) {
            int nextr = nowr + dr[d];
            int nextc = nowc + dc[d];
            h /= 2;

            if (!boundaryCheck(nextr, nextc)) break;
            if (map[nextr][nextc] == 1) break;
            if (h == 0) break;
            heat[nextr][nextc] += h;
            nowr = nextr;
            nowc = nextc;
        }
    }
}
int chain() {
    int cnt = 0;
    for (int i = 1; i <= K; i++) {
        if (volcanoes[i].explosion) continue;
        if (heat[volcanoes[i].r][volcanoes[i].c] + volcanoes[i].magma < volcanoes[i].p) continue;

        cnt++;
        volcanoes[i].explosion = true;
        heatSpread(i);
    }

    return cnt;
}
void explode() {
    for (int i = 1; i <= K; i++) {
        if (volcanoes[i].magma < volcanoes[i].p) continue;
        volcanoes[i].explosion = true;
        heatSpread(i);
    }
}
void pressureIncrease() {
    for (int i = 1; i <= K; i++) {
        volcanoes[i].magma += 10;
    }
}
void findRoute(int idx) {
    int visit[21][21];
    memset(visit, 0, sizeof(visit));
    visit[N - 1][N - 1] = 1;
    map[turtles[idx].r][turtles[idx].c] = 0;

    queue <pair<int, int>> q;
    q.push({ N - 1, N - 1 });

    while (!q.empty()) {
        int nowr = q.front().first;
        int nowc = q.front().second;
        q.pop();

        for (int d = 3; d >= 0; d--) {
            int nextr = nowr + dr[d];
            int nextc = nowc + dc[d];

            if (!boundaryCheck(nextr, nextc)) continue;
            if (map[nextr][nextc]) continue;
            if (visit[nextr][nextc]) continue;
            visit[nextr][nextc] = visit[nowr][nowc] + 1;
            q.push({ nextr, nextc });
        }
    }

    // 최단경로 존재하지 않음
    if (visit[turtles[idx].r][turtles[idx].c] == 0) {
        map[turtles[idx].r][turtles[idx].c] = 2;
        return;
    }

    // 최단경로 존재
    for (int d = 0; d < 4; d++) {
        int nextr = turtles[idx].r + dr[d];
        int nextc = turtles[idx].c + dc[d];

        if (!boundaryCheck(nextr, nextc)) continue;
        if (visit[turtles[idx].r][turtles[idx].c] == visit[nextr][nextc] + 1) {
            map[nextr][nextc] = 2;
            turtles[idx].r = nextr;
            turtles[idx].c = nextc;
            break;
        }
    }
}
bool turtleMove(int turn) {
    bool over = true;
    for (int i = 1; i <= M; i++) {
        if (turtles[i].r == N - 1 && turtles[i].c == N - 1) continue;
        if (turtles[i].dead) continue;

        findRoute(i);
        if (turtles[i].r == N - 1 && turtles[i].c == N - 1) {
            turtles[i].t = turn;
            map[N - 1][N - 1] = 0;
        }
        over = false;
    }
    return over;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // input
    cin >> N >> M >> K;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> map[i][j];
        }
    }
    for (int i = 1; i <= M; i++) {
        cin >> turtles[i].r >> turtles[i].c;
        map[turtles[i].r][turtles[i].c] = 2;
    }
    for (int i = 1; i <= K; i++) {
        cin >> volcanoes[i].r >> volcanoes[i].c >> volcanoes[i].p;
    }

    // simulation
    int turn = 1;
    while (turn <= 100) {
        bool over = turtleMove(turn);
        if (over) {
            break;
        }
        pressureIncrease();
        explode();
        while (1) {
            int ret = chain();
            if (ret == 0)
                break;
        }
        fossilization();
        environInit();
        
        turn++;
    }

    // output
    for (int i = 1; i <= M; i++) {
        cout << turtles[i].t << "\n";
    }

    return 0;
}