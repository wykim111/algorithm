/*
    < 구현 >

    1. N과 M중 가장 큰 값을 기준으로 vector 생성
    2. old_vt 탐색
        for(int i=0; i < old_vt.size();i++)
        {
            swap(current_vt[i], old_vt[i])

            current_vt의 총 합을 구함
            최댓값 업데이트

            swap(current_vt[i], old_vt[i])
        }

    3. 최댓값 출력.
*/


#include <iostream>
#include <algorithm>
#include <vector>

#include <climits>
using namespace std;

int N, M;

vector<int> old_vt;
vector<int> current_vt;
int decide_size = 0;

int ans = INT_MIN;
int origin_current_sum = 0;

void input()
{
    cin >> N >> M;

    decide_size = max(N, M);

    old_vt.resize(decide_size, 0);
    current_vt.resize(decide_size, 0);

    for(int i = 0;i < N;i++)
    {
        int point;

        cin >> point;

        current_vt[i] = point;
    }

    
    for(int i = 0;i < M;i++)
    {
        int point;

        cin >> point;

        old_vt[i] = point;
    }


}

int get_sum()
{
    int sum = 0;

    for(int i=0;i<current_vt.size();i++)
    {
        sum += current_vt[i];
    }

    return sum;
}

void solution()
{
    origin_current_sum = get_sum();


    for(int i=0;i < decide_size; i++)
    {
        int sum = 0;
        swap(current_vt[i], old_vt[i]);
        sum = get_sum();

        ans = max(sum,ans);

        swap(current_vt[i], old_vt[i]);

    }

    if((ans - origin_current_sum) <= 0)
    {
        cout << "0" << '\n';
    }
    else
    {
        cout << ans - origin_current_sum << '\n';
    }

}


int main()
{
    input();
    solution();

    return 0;
}
