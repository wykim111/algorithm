/*
        < 백트래킹 - Subset> 

1. 도로 칸은 0 ~ m - 1 (m개).
2. 외발자전거 1대 = (시작 s, 간격 d)로 도로 끝에서 끝까지 완주. -d·+d로 뻗은 0 ~ m - 1 안의 모든 칸이 입력에 있어야 함 (빈칸 하나라도 밟으면 탈락).
3. 여러 대가 같은 칸을 밟아도 입력에는 1번만 나옴.


================================================
        
0. 자료형 정의 
typedef struct _bike
{
        int start;      // 시작
        int d;          // 공차
        int occupied;   //밟는 칸
}bike;

1. 거리 테이블 구성
        for (int i = 0; i < n; i++)
        {
                dist_vt[i] = -1;
        }
2. 유효한 자전거 집합 구성
        2-1. 입력된 숫자에 대해 오름차순 구성
        2-2. 자전거 집합 구성
        for(int i= 0 ~ (n-1))
        {
        
                // d : 공차
                for(int d = bike_vt[i] + 1; d <= m; d++)
                {

                        // 공차를 기준으로 유효한 자전거 집합 구성
                        // +d
                        valid = true;
                        occupied = 0;
                        for(int s = bike_vt[i]; s < m; s += d)
                        {
                                if ( dist_vt[s] == 빈 칸)
                                {
                                        valid = false;

                                        break;
                                }
                                occupied |= (1 << dist_vt[s]);       
                                
                        }
                        
                        used_mask[occupied] = 1;
                
                        if(valid && used_mask{occupied])
                        {
                                bike_set_vt에 정보 저장
                        }

                      

                }    


        }

3. 탐색
        go(int dep, int bike_subset, pick_cnt)
        {
                //base case : 후보군을 모두 탐색한 경우
                if(dep == bike_set_vt.size())
                {
                        // (모든 비트가 전부 채워진 경우 )
                                pick_cnt에 대해 최솟값 업데이트
                
                        return;
                }

                //dep번째 후보 자전거를 선택하지 않은 경우
                go(dep+1, bike_subset, pick_cnt);

                //dep번째 후보 자전거를 선택한 경우
                go(dep+1, bike_subset | bike_set_vt[dep].occupied, pick_cnt+1);

        }
        


*/

#include <iostream>
#include <algorithm>
#include <vector>

#include <cstring>
#include <climits>
using namespace std;



typedef struct _bike
{
        int start;
        int d;
        int occupied;
}bike;


int m, n;
int used_mask[1024];
vector<bike> bike_set_vt;
vector<int> bike_vt;

vector<int> dist_table_vt;

int min_ans = INT_MAX;

void init()
{
        memset(used_mask,0x00,sizeof(used_mask));
        
        bike_vt.clear();
        bike_set_vt.clear();
        dist_table_vt.clear();

        min_ans = INT_MAX;

}

void input()
{
        //cin >> m >> n;

        for(int i=0;i < n ;i++)
        {
                int dist;

                cin >> dist;

                bike_vt.push_back(dist);
        }

}


void go(int dep, int bike_subset, int pick_cnt)
{
        //가지치기 1. pick_cnt가 최솟값을 이미 벗어난 경우
        if(pick_cnt > min_ans)
                return;
        //가지치기 2. 이미 bike_subset이 모든 길을 다 탐색 완료한 경우
        if(bike_subset == ((1 << n) - 1))
        {
                min_ans = min(min_ans, pick_cnt);

                return;
        }

        //base case : 후보군을 모두 탐색한 경우
        if(dep == bike_set_vt.size())
        {
                if(bike_subset == ((1 << n) -1))
                {
                        min_ans = min(min_ans, pick_cnt);

                }
                return;
        }

      

        //dep번째 후보 자전거를 선택한 경우
        go(dep+1, bike_subset | bike_set_vt[dep].occupied, pick_cnt+1);

        //dep번째 후보 자전거를 선택하지 않은 경우
        go(dep+1, bike_subset, pick_cnt);

}


void solution()
{
        //오름차순 정렬
        sort(bike_vt.begin(), bike_vt.end());

        
        dist_table_vt.assign(m, -1);

        for(int i=0;i < n;i++)
        {
                dist_table_vt[bike_vt[i]] = i;
        }

        //집합 구성
        for(int i=0;i<n;i++)
        {
                //공차를 기준으로 유효한 자전거 집합 구성
                // +d
                for(int d = bike_vt[i] + 1; d <= m; d++)
                {
                        
                        bool valid = true;
                        int occupied = 0;

                        for(int s = bike_vt[i]; s < m; s += d)
                        {
                                if ( dist_table_vt[s] == -1)
                                {
                                        valid = false;
                                        break;
                                }
                                occupied |= (1 << dist_table_vt[s]);
                        }

                        if(valid && !used_mask[occupied])
                        {
                                used_mask[occupied] = 1;
                                bike_set_vt.push_back({bike_vt[i], d, occupied});
                        }
                }
        }
#if 0
        cout <<"bike_subset_size =  " << bike_set_vt.size() << '\n';

        for(int i=0;i<bike_set_vt.size();i++)
        {
                cout << bike_set_vt[i].d << ' ' << bike_set_vt[i].occupied << ' ' << bike_set_vt[i].start << '\n';
        }
#endif

        go(0,0,0);

        cout << min_ans << '\n';
}


int main()
{
        ios::sync_with_stdio(NULL);
        cin.tie(NULL);
        cout.tie(NULL);

        while(cin >> m >> n)
        {
                init();
                input();
                solution();
        }

        return 0;
}




