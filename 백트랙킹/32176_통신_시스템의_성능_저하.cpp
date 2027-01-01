/*
    < 백트래킹 - subset >

    1. 데이터 타입 정의
        typedef struct _node 
        {
            int y;
            int x;
            int dist;
        } node;
    2. node 정보를 vector에 저장.
    3. 탐색
            void go(int dep, int dist, int maxY, int maxX, int minY, int minX)
            {
                //가지치기 : K1, K2개의 노드를 선택할 수 없는 경우
                // K1개의 노드를 선택할 수 있는 경우 (M - dep + node_subset_vt.size() >= K1 && node_subset_vt.size() <= K1)
                // K2개의 노드를 선택할 수 있는 경우 (M - dep + node_subset_vt.size() >= K2 && node_subset_vt.size() <= K2)
                // 하나라도 선택을 만족시키지 못하는 경우 가지치기
                

                if (dep == M)
                {
                    //낮의 경우
                    if(subset_vt.size() == k1)
                    {
                        // 최대 통신 성능의 저하 수치
                        // 낮의 최댓값 업데이트
                    }

                    if(subset_vt.size() == k2)
                    {
                        // 최대 통신 성능의 저하 수치
                        // 밤의 최댓값 업데이트
                    }

                    return;
                }

                //dep번쨰 노드를 선택하는 경우
                // 임시 변수에 좌표의 최대, 최소 값을 업데이트
                // 임시 변수에 거리 합을 업데이트
                go(dep+1, dist + get_dist(node_vt[dep]), temp_maxY, temp_maxX, temp_minY, temp_minX);
                // 임시 변수에 거리 합을 원복

                //dep번째 노드를 선택하지 않은 경우
                go(dep+1, dist, maxY, maxX, minY, minX);

            }

    4. 최대 통신 성능의 저하 수치 계산
        4-1. P : 거리 합
            subset_vt의 인덱스를 참조하여 거리 계산
        4-2. U : 직사각형 범위
            4-2-1. subset_vt의 인덱스를 참조하여 각 좌표를 추출하여, 행과 열의 최대 길이를 구함
            4-2-2. 행의 최대 길이와 열의 최대 길이를 곱함
                width_len = max_pos_x - min_pos_x;
                height_len = max_pos_y - min_pos_y;

        4-3. C : 통신 성능 저하 수치
            max(P-U, 0)


*/

#include <iostream>
#include <algorithm>
#include <vector>
#include <string>

#include <cstring>
#include <climits>
#include <cmath>

using namespace std;

typedef struct _node
{
    int y;
    int x;
    int dist;
}node;


int N, M; // 맵의 크기, 노드의 갯수
int K1, K2; // 낮, 밤에 활성화되는 노드의 수

vector<node> node_subset_vt;
vector<node> node_vt;

node stStartBaseStation;

char input_table[10][10];

int max_day_ans = INT_MIN;
int max_night_ans = INT_MIN;

void input()
{
    cin >> N >> M >> K1 >> K2;

    for(int i = 0; i < N; i++)
    {
        cin >> input_table[i];

        for(int j=0; j < N;j++)
        {

            //해당 지점의 데이터가 비활성화 된 노드인 경우
            if(input_table[i][j] == 'N') 
            {
                node tempNode;

                tempNode.y = i;
                tempNode.x = j;
                tempNode.dist = 0;

                node_vt.push_back(tempNode);
            }
            else if(input_table[i][j] == 'B') // 기지국 위치
            {
                stStartBaseStation.y = i;
                stStartBaseStation.x = j;
                stStartBaseStation.dist = 0;
                   
            }
        }
    }
}

int get_rec(int maxY, int maxX, int minY, int minX)
{
    int widthLen = maxX - minX + 1;
    int heightLen = maxY - minY + 1;

    return widthLen * heightLen;
}

//서로 다른 두 칸 
//(a, b), (c, d) 사이의 거리는 |a - c| + |b - d|로 계산
int get_dist(node paramNode)
{
    int calc_dist = 0;

    calc_dist = abs(paramNode.y - stStartBaseStation.y) + abs(paramNode.x - stStartBaseStation.x);

    return calc_dist;
}

void go(int dep, int dist, int maxY, int maxX, int minY, int minX)
{

    //가지치기 (K1, K2개의 노드를 선택할 수 없는 경우
    bool k1_flag = false;
    bool k2_flag = false;

    k1_flag =  M - dep + node_subset_vt.size() >= K1 && node_subset_vt.size() <= K1;
    k2_flag =  M - dep + node_subset_vt.size() >= K2 && node_subset_vt.size() <= K2;



    if(!k1_flag && !k2_flag)
    {
        return;
    }

    if(dep == M)
    {
        int active_node_cnt = node_subset_vt.size();

        // 낮(K1)인 경우
        if(active_node_cnt == K1)
        {
            /*
                최대 통신 성능의 저하 수치 계산
                1. 활성화된 노드 간 거리의 합을 구함
                2. 직사각형의 넓이를 구함
                3. (1번 - 2번)
            */
            //Subset debug
#if 0
            cout << "Subset: ";
            for(int i = 0; i < node_subset_vt.size();i++)
            {
                cout << "(" << node_subset_vt[i].y << ", " << node_subset_vt[i].x << ") ";
            }
            cout << '\n';

            cout << "dist: " << dist << '\n';
            cout << "maxY: " << maxY << ", maxX: " << maxX << '\n';
#endif
            int temp_performance = active_node_cnt > 0 ? dist - get_rec(maxY,maxX, minY, minX) : 0;

            if(temp_performance < 0)
            {
                temp_performance = 0;
            }

            /*
                최댓값 업데이트

            */
           max_day_ans = max(max_day_ans, temp_performance);


        }

        // 밤(K2)인 경우
        if(active_node_cnt == K2)
        {
            /*
                최대 통신 성능의 저하 수치 계산
                1. 활성화된 노드 간 거리의 합을 구함
                2. 직사각형의 넓이를 구함
                3. (1번 - 2번)
            */

        int temp_performance = active_node_cnt > 0 ? dist - get_rec(maxY,maxX, minY, minX) : 0;
#if 0
            cout << "get_rec(maxY,maxX): " << get_rec(maxY,maxX, minY, minX) << '\n';
            cout << "temp_performance: " << temp_performance << '\n';
#endif       
            if(temp_performance < 0)
            {
                temp_performance = 0;
            }
            //최댓값 업데이트
            max_night_ans = max(max_night_ans, temp_performance);
        }

        return;
    }

    //dep번쨰 노드를 활성화 하는 경우
    node_subset_vt.push_back(node_vt[dep]);
    dist += get_dist(node_vt[dep]);

    int temp_minY = min(minY, node_vt[dep].y);
    int temp_minX = min(minX, node_vt[dep].x);
    int temp_maxY = max(maxY, node_vt[dep].y);
    int temp_maxX = max(maxX, node_vt[dep].x);

    go(dep+1, dist, temp_maxY, temp_maxX, temp_minY, temp_minX);
    
    dist -= get_dist(node_vt[dep]);
    node_subset_vt.pop_back();
    
    //dep번쨰 노드를 활성화 하지 않은 경우
    go(dep+1, dist, maxY, maxX, minY, minX);
}


void solution()
{
    //각 노드와 기지국간의 거리 업데이트
    for(int i = 0; i < node_vt.size();i++)
    {
        node_vt[i].dist = get_dist(node_vt[i]);
    }

#if 0

    cout << "node_vt: ";
    for(int i = 0; i < node_vt.size();i++)
    {
        cout << "(" << node_vt[i].y << ", " << node_vt[i].x << ") ";
    }
    cout << '\n';
#endif


    //백트래킹 탐색 (Subset)
    go(0, 0, 0, 0, INT_MAX, INT_MAX);

    cout << max_day_ans << '\n';
    cout << max_night_ans << '\n';


}


int main()
{
    ios::sync_with_stdio(NULL);
    cin.tie(NULL);
    cout.tie(NULL);

    input();
    solution();

    return 0;
}
