#include <cstdlib>
#include <ctime>
#include <deque>
#include <utility>
// 4개의 스테이지 맵을 담은 3차원 전역 배열 (25x25 크기)
// 0: 빈 공간, 1: 일반 벽, 2: 면역 벽(모서리)
int mapset[4][25][25] = {
    {   // [Stage 1] 내부 벽 없음 (가장자리 테두리만 존재)
        {2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,4,4,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2}
    },
    {   // [Stage 2] 정중앙 가로 벽 1개 (인덱스 12줄)
        {2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,3,4,4,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,1}, // <-- 중앙 가로 벽
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2}
    },
    {   // [Stage 3] 좌우 대칭 세로 벽 2개
        {2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,4,4,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1}, // <-- 좌(6) 우(18) 세로 벽
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2}
    },
    {   // [Stage 4] 'ㄷ'자 형태 벽 3개 (상, 하, 좌)
        {2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,1}, // <-- 1. 상단 가로 벽
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1}, // <-- 2. 좌측 세로 벽
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,3,4,4,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,1}, // <-- 3. 하단 가로 벽
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2}
    }
};
const int turn_seq[4][3] = {
    { 3, 2, 1}, 
    { 2, 3, 0}, 
    { 0, 1, 3}, 
    { 1, 0, 2}  
};
/*
struct stage {
	int stage_num;
	int sx = 9, sy = 16;
	
    int tick = 1000;
	bool ismission = false;
	int item = 0;
	int map[25][25]{};
}s1,s2,s3,s4;
struct mission {
    int len=0;
    int plus=0;
    int poison=0;
    int gate=0;
    int cplus = 0, cpoison = 0, cgate = 0, count_time = 0, slen = 3;
    int total_point = 0;
    bool success_plus() {
        return cplus >= plus;
    }
    bool success_poison() {
        return cpoison >= poison;
    }
    bool success_len() {
        return len <= slen;
    }
    bool success_gate() {
        return gate <= cgate;
    }
};
struct item {
   
    int x;
    int y;
    int life = 5000;
    item(int y,int x) {
        this->x = x;
        this->y = y;
    }
};
struct Gate {
    int gx1, gy1, gx2, gy2;
    bool isactive = false;
    int life = 10000;
    Gate(int a, int b, int c, int d) {
        this->gx1 = b;
        this->gy1 = a;
        this->gx2 = d;
        this->gy2 = c;
    }
};
using namespace std;
int main() {
	srand(time(NULL));
	stage stage_arr[4] = {s1,s2,s3,s4};
    mission mission_arr[4];
    for (int i = 0; i < 4; i++) {
        mission_arr[i].len = (rand() % 10) + 5;
        mission_arr[i].plus = rand() % 8;
        mission_arr[i].poison = rand() % 4;
        mission_arr[i].gate = rand() % 3;
    }
    stage_arr[3].tick = 500;
    stage_arr[2].tick = 500;
    stage curr_stage;
    mission curr_mission;
    int stage_num = 0;
    int dx[4]{ 0,0,-1,1 };
    int dy[4]{ -1,1,0,0 };
    bool success = true;
    while (success) {

        curr_stage = stage_arr[stage_num];
        curr_mission = mission_arr[stage_num];
        deque<pair<int, int>> walls;
        int curr_dir = 2;//좌 셋팅
        //맵 복사하기 처음 시작 head (9행 16열)
        for (int i = 0; i < 25; i++) {
            for (int j = 0; j < 25; j++) {
                if (mapset[stage_num][i][j] == 1) walls.push_back({ i,j });
                curr_stage.map[i][j] = mapset[stage_num][i][j];
            }
        }
        deque<pair<int, int>> snake{ {9,16},{9,17},{9,18} };
        item* itemdb[3]{};
        Gate* gate=nullptr;
        int wait_delgate = 0;
        //스테이지 시작
        while (!curr_stage.ismission) {
            if (gate && gate->isactive) {
                if (wait_delgate == 0) {
                    curr_stage.map[gate->gy1][gate->gx1] = 1;
                    curr_stage.map[gate->gy2][gate->gx2] = 1;
                    delete gate;
                    curr_mission.gate++;
                }
                wait_delgate--;
            }
            //life 주기 업데이트
            for (item*& i : itemdb) {
                if (i) {
                    if (i->life <= 0) {
                        curr_stage.map[i->y][i->x] = 0;
                        delete i;
                        i = nullptr;
                        curr_stage.item--;
                        break;
                    }
                    i->life -= curr_stage.tick;

                }
            }
            if (gate) {
                if (gate->life <= 0) {
                    curr_stage.map[gate->gy1][gate->gx1] = 1;
                    curr_stage.map[gate->gy2][gate->gx2] = 1;
                    delete gate;
                }
                gate->life -= curr_stage.tick;

            }
            int e;
            if (snake.size() > 9) {
                int event[4] = { 1,2,3 };
                e = event[rand() % 4];

            }
            else {
                int event[3] = { 1,2 };
                e = event[rand() % 3];
            }
            switch (e) {
            case 1:
                if (curr_stage.item < 3) {
                    int nx = rand() % 24 + 1;
                    int ny = rand() % 24 + 1;
                    if (curr_stage.map[ny][nx] == 0) curr_stage.map[ny][nx] = 5;
                    for (item*& i : itemdb) {
                        if (!i) {
                            i = new item(ny, nx); //이거 5 type은 없애도되지않나?
                            break;
                        }
                    }
                    curr_stage.item++;
                    curr_mission.slen++;
                }
                break;
            case 2:
                if (curr_stage.item < 3) {
                    int nx = rand() % 24 + 1;
                    int ny = rand() % 24 + 1;
                    if (curr_stage.map[ny][nx] == 0) curr_stage.map[ny][nx] = 6;
                    for (item*& i : itemdb) {
                        if (!i) {
                            i = new item(ny, nx);
                            break;
                        }
                    }
                    curr_stage.item++;
                }
                break;
            case 3:
                if (!gate) {
                    int i = rand() % walls.size();
                    int j = rand() % walls.size();
                    while (i == j) {
                        j = rand() % walls.size();
                    }
                    curr_stage.map[walls[i].first][walls[i].second] = 7;
                    curr_stage.map[walls[j].first][walls[j].second] = 7;
                    gate = new Gate(walls[i].first, walls[i].second, walls[j].first, walls[j].second);

                }
                break;
            }
            //상하좌우 0,1,2,3
            //int ch = getch();
            //반대방향의 키가 입력됐을때
            //if (ch == KEY_UP && curr_dir = 1) {success =false; break;}
            //else if (ch == KEY_DOWN && curr_dir = 0) {success=false; break;}
            //else if (ch == KEY_LEFT && curr_dir = 3) {success=false; break;}
            //else if (ch == KEY_RIGHT && curr_dir = 2) {success=false; break;}

            int ny = snake.front().first + dy[curr_dir];
            int nx = snake.front().second + dx[curr_dir];


            //경계 벗어나거나 벽에 부딪히면 or 자기 몸통
            if (1 > nx || nx > 24 || 1 > ny || ny > 24 || curr_stage.map[ny][nx] == 1 || curr_stage.map[ny][nx] == 4) {
                success = false;
            }
            else if (curr_stage.map[ny][nx] == 5) {
                //늘어나는 아이템
                curr_mission.cplus++;
                for (item*& i : itemdb) {
                    if (i && i->y == ny && i->x == nx) {
                        delete i;
                        i = nullptr;
                        curr_stage.item--;
                    }
                }

            }
            else if (curr_stage.map[ny][nx] == 6) {
                //줄어드는 아이템
               
                for (int i = 0; i < 2; i++) {
                    int cy = snake.back().first;
                    int cx = snake.back().second;
                    snake.pop_back();
                    curr_stage.map[cy][cx] = 0;
                }
                curr_mission.cpoison++;
                curr_mission.slen--;
                for (item*& i : itemdb) {
                    if (i && i->y == ny && i->x == nx) {
                        delete i;
                        i = nullptr;
                        curr_stage.item--;
                    }
                }
            }
            else if (curr_stage.map[ny][nx] == 7) {

                //텔레포트
                if (gate && !gate->isactive) {
                    gate->isactive = true;
                    wait_delgate = snake.size();
                }

                int out_x = (gate->gx1 == nx) ? gate->gx2 : gate->gx1;
                int out_y = (gate->gy1 == ny) ? gate->gy2 : gate->gy1;
                //고정 하드코딩(가장자리)
                if (out_x == 0) {
                    nx = 1;
                    ny = out_y;
                    curr_dir = 3;
                }
                else if (out_x == 24) {
                    nx = 23;
                    ny = out_y;
                    curr_dir = 2;
                }
                else if (out_y == 0) {
                    nx = out_x;
                    ny = 1;
                    curr_dir = 1;
                }
                else if (out_y == 24) {
                    nx = out_x;
                    ny = 23;
                    curr_dir = 0;
                }
                else {
                    //그 외의 가장자리가 아닐경우

                    //case 1: 진출 방향이 자유로울 경우 -> 진행방향
                    nx = out_x + dx[curr_dir];
                    ny = out_y + dy[curr_dir];

                    if (curr_stage.map[ny][nx] == 1) {
                        for (int i = 0; i < 4; i++) {
                            int tmp_dir = turn_seq[curr_dir][i];
                            nx = out_x + dx[tmp_dir];
                            ny = out_y + dy[tmp_dir];
                            if (curr_stage.map[ny][nx] != 1) {
                                curr_dir = tmp_dir;
                                break;
                            }
                        }

                    }
                }
            }
                else {
                        //그냥 일반 이동
                        int cy = snake.back().first;
                        int cx = snake.back().second;
                        snake.pop_back();
                        curr_stage.map[cy][cx] = 0;
                    }
                    int old_x = snake.front().second;
                    int old_y = snake.front().first;
                    snake.push_front({ ny,nx });
                    curr_stage.map[ny][nx] = 3;
                    curr_stage.map[old_y][old_x] = 4;
                    if (snake.size() < 3) { success = false; break; }
                    //매번 마지막에 미션 여부 판단
                    if (curr_mission.success_plus() && curr_mission.success_poison()
                        && curr_mission.success_gate() && curr_mission.success_len()) {
                        curr_stage.ismission = true;
                    }
                
                
                
            }
            //해당 스테이지 마무리
            if (stage_num == 4) {
                //승리코드

            };
            stage_num++;
            return 0;
        }
    }
    */