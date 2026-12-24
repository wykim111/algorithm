/*
    < 수학 - 사칙연산 >

    1. 수면은 20 ~ 23 혹은 0 ~ 3시에 잠듬
    2. 기상은 5 ~ 10
    3. sleep_time 조건에 따라 wake_time 보정
        if (sleep_time이 20 ~ 23인 경우)
        {
            wake_time += 24;
        }
    4. 수면 시간 출력
        wake_time -= sleep_time;    

*/



#include <iostream>

using namespace std;

int sleep_time = 0;
int wake_time = 0;


void input()
{
    cin >> sleep_time;
    cin >> wake_time;
}

void solution()
{
    if(sleep_time >= 20 && sleep_time < 24)
    {
        wake_time += 24;
    }

    cout << wake_time - sleep_time << '\n';
}


int main()
{
    input();
    solution();

    return 0;
}
