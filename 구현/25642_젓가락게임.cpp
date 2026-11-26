/*
    < 구현 >

    1. 용태(A), 유진(B) 순서대로 시작
        1-1. 용태가 유진을 친 경우
            sum_B += sum_A;
        1-2. 유진이 용태를 친 경우
            sum_A += sum_B;
    2. A 혹은 B가 5이상이 될때까지 반복
        2-1. sum_A가 5이상이면 B 승리
        2-2. sum_B가 5이상이면 A 승리


*/

#include <iostream>
#include <algorithm>

using namespace std;

int A, B;

void input()
{
    cin >> A >> B;
}

void solution()
{
    int sum_A = A;
    int sum_B = B;
    int i = 0;

    while(true)
    {
        if( (i % 2) == 0)
        {
            sum_B += sum_A;
        }
        else
        {
            sum_A += sum_B;
        }

        if(sum_A >= 5)
        {
            cout << "yj" << '\n';

            break;
        }

        if(sum_B >= 5)
        {
            cout << "yt" << '\n';
         
            break;
        }

        ++i;
    }
}


int main()
{
    input();
    solution();

    return 0;
}
