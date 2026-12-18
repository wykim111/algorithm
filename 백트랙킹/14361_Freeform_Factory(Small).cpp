/*
    <백트래킹 - Subset, Permutation, BitMasking>
    1. 입력된 문자열에 대해 bitmasking으로 저장
    2. 부분집합 탐색
    void subset_go(int group_cnt, int dep, int money)
    {
        if(group_cnt == N)
        {
            // 순열을 이용해서 최소 달러 카운트

            return;
        }

        if(dep == N)
        {
            subset_go(group_cnt+1, 0, money);

            return;
        }

        if(group_cnt번째 작업자가 dep번째 기계를 조작할 수 없는 경우)
        {
            //dep번째 기계를 조작할 수 있도록 가르침
            worker[group_cnt] |= (1 << dep);
            go(group_cnt, dep+1, money+1);
            worker[group_cnt] &= ~(1 << dep); 


            //dep번째 기계를 조작할 수 있도록 가르치지 않음
            go(group_cnt, dep+1, money);
        

        }

        //group_cnt번째 작업자가 dep번째 기계를 조작할 수 있는 경우
        go(int group_cnt, dep, money)

    }

    3. 순열을 이용해서 최소 달러 카운트
        3-1. 0부터 N-1까지의 작업자를 순회
        3-2. 작업자가 조작할 수 있는 기계를 순열로 선택
        3-3. 순열로 선택된 기계를 조작하는 데 필요한 달러 카운트를 부분집합으로 구성된 작업자 비트마스킹과 비교
        3-4. 최소 달러 카운트 업데이트
        3-5. 최소 달러 카운트 출력



*/

#include <iostream>
#include <algorithm>
#include <vector>
#include <string>

#include <cstring>
#include <climits>
using namespace std;

int T;
int N;
int worker[4];
int min_money = INT_MAX;
bool worker_visited[4];
bool machine_visited[4];

void init()
{
    memset(worker, 0, sizeof(worker));
    min_money = INT_MAX;
    memset(worker_visited, false, sizeof(worker_visited));
    memset(machine_visited, false, sizeof(machine_visited));

}

void input()
{
    cin >> N;

    
    for(int i = 0; i < N; i++)
    {
        string input_str;

        cin >> input_str;

        for(int j = 0; j < input_str.length(); j++)
        {
            //k번째 문자가 1인 경우, 1을 k번째까지 왼쪽으로 이동.
            if(input_str[j] == '1')
            {
                worker[i] |= (1 << j);
            }
        }
    }
#if 0
    //비트마스킹 확인
    for(int i=0; i < N; i++)
    {
        cout << worker[i] << " ";
    }
    cout << '\n';
#endif
}


bool permutation_go(int dep, int worker_cnt, int machine_cnt, int money)
{
    if(dep == N)
    {
        if(worker_cnt == N && machine_cnt == N)
        {
#if 0
            cout << "worker_cnt: " << worker_cnt << " machine_cnt: " << machine_cnt << " money: " << money << '\n';

            for(int i=0;i<N;i++)
            {
                cout << worker[i] << " ";
            }
            cout << '\n';
                
#endif

            return true;
        }
        else
        {
            return false;
        }
    }

    for(int i = 0; i < N; i++)
    {
        if(worker_visited[i] == true)
        {
            continue;
        }

        bool pick_flag = false;

        for(int j = 0; j < N; j++)
        {
            if(machine_visited[j] == true)
            {
                continue;
            }

            if((worker[i] & (1 << j)) != 0) // i번째 작업자가 j번째 기계를 조작할 수 있는 경우
            {
                worker_visited[i] = true;
                machine_visited[j] = true;
                pick_flag = true;        

                if(permutation_go(dep+1, worker_cnt+1, machine_cnt+1, money) == true)
                {
                    worker_visited[i] = false;
                    machine_visited[j] = false;
                
                    //return true;
                }
                else
                {
                    worker_visited[i] = false;
                    machine_visited[j] = false;

                    return false;
                }

            }
        } // j for

        // i번째 작업자가 조작할 수 있는 기계를 찾지 못한 경우
        if(pick_flag == false)
        {
            return false;
        }
    }

    return true;
}

void subset_go(int group_cnt, int dep, int money)
{
    if(money >= min_money)
    {
        return;
    }

    if(group_cnt == N)
    {
#if 0
        //부분집합으로 구성된 작업자 비트마스킹 확인
        for(int i = 0; i < N; i++)
        {
            cout << worker[i] << " ";
        }
        cout << '\n';

        cout << "money: " << money << '\n';
#endif

        if(permutation_go(0, 0, 0, money) == true)
        {
            min_money = min(min_money, money);
        }

        return;
    }

    if(dep == N)
    {
        subset_go(group_cnt+1, 0, money);

        return;
    }

    //group_cnt번째 작업자가 dep번째 기계를 조작할 수 있는 경우
    if((worker[group_cnt] & (1 << dep)) != 0)
    {
        subset_go(group_cnt, dep+1, money);
        return;
    }

    if((worker[group_cnt] & (1 << dep)) == 0)
    {
        //dep번째 기계를 조작할 수 있도록 가르침
        worker[group_cnt] |= (1 << dep);
        subset_go(group_cnt, dep+1, money+1);
        worker[group_cnt] &= ~(1 << dep); 

        //dep번째 기계를 조작할 수 있도록 가르치지 않음
        subset_go(group_cnt, dep+1, money);
    }

}

void solution(int tc)
{
    subset_go(0, 0, 0);
    //Case #i: 답
    cout << "Case #" << tc << ": " << min_money << '\n';
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> T;
   
    for(int i = 1; i <= T; i++)
    {
       init();
       input();
       solution(i);
    }

    return 0;
}
