/*
    < 수학 >

    1. 각각 S, M, L, XL, XXL, XXXL에 대해 각각 저장.
    2. 입력 한 T, P를 기준으로 묶음.
    3. 셔츠를 T장 묶어서 카운트
        3-1. T로 나누어 나머지가 존재하면 (몫 + 1)개 카운트
    4. 펜을 P자루씩 묶어서 카운트
        4-1. 몫과 나머지 출력.
*/

#include <iostream>

using namespace std;

int N;
int S_cnt, M_cnt, L_cnt, XL_cnt, XXL_cnt, XXXL_cnt;
int T, P;


void input()
{
    cin >> N;

    cin >> S_cnt >> M_cnt >> L_cnt >> XL_cnt >> XXL_cnt >> XXXL_cnt;

    cin >> T >> P;
}

void solution()
{
    int shirts_group_cnt = 0;
    int pen_group_cnt = 0;
    int remain_pen_cnt = 0;

    shirts_group_cnt += (S_cnt / T);
    shirts_group_cnt += (((S_cnt % T) > 0) ? 1 : 0);

    shirts_group_cnt += (M_cnt / T);
    shirts_group_cnt += (((M_cnt % T) > 0) ? 1 : 0);

    shirts_group_cnt += (L_cnt / T);
    shirts_group_cnt += (((L_cnt % T) > 0) ? 1 : 0);

    shirts_group_cnt += (XL_cnt / T);
    shirts_group_cnt += (((XL_cnt % T) > 0) ? 1 : 0);

    shirts_group_cnt += (XXL_cnt / T);
    shirts_group_cnt += (((XXL_cnt % T) > 0) ? 1 : 0);

    shirts_group_cnt += (XXXL_cnt / T);
    shirts_group_cnt += (((XXXL_cnt % T) > 0) ? 1 : 0);


    pen_group_cnt = (N / P);
    remain_pen_cnt = (N % P);


    cout << shirts_group_cnt << '\n';
    cout << pen_group_cnt << ' ' << remain_pen_cnt << '\n';

}

int main()
{
    input();
    solution();

    return 0;
}