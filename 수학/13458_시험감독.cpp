/*
 *              < 수학 >
 *      1. N개의 시험장
 *      2. 총 감독관 / 부 감독관
 *              2-1. 총감독관 : 감시할 수 있는 응시자의 수 B명, 각각의 시험장에 1명
 *              2-2. 부감독관 : 감시할 수 있는 응시자의 수 C명, 각각의 시험장에 여러명
 *=============================================================================================================
 *       1. 총 감독관은 방의 수 명
 *       2. room_vt[i] -= B;
 *              2-1. room_vt[i]가 음수인 경우, 0으로 처리
 *       3. 부 감독관은 (room_vt[i] + C-1) / C 명
 *
 *
 */

#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

int N;
vector<int> room_vt;
long long int main_super, sub_super; // 총감독관, 부감독관


void input(void)
{
        cin >> N;

        for(int i=0; i < N; i++)
        {
                int student;

                cin >> student;

                room_vt.push_back(student);

        }

        cin >> main_super  >> sub_super;
}

void solution(void)
{
        long long int super_cnt = 0;


        // 총감독관
        super_cnt += N;

        for(int i=0;i<N;i++)
        {
                room_vt[i] -= main_super;

                if(room_vt[i] < 0)
                {
                        room_vt[i] = 0;
                }
        }


        // 부감독관
        for(int i=0;i<N;i++)
        {
                super_cnt += ((room_vt[i] + (sub_super-1)) / sub_super);

        }

        cout << super_cnt << '\n';

}


int main(int argc, char* argv[])
{
        input();
        solution();

        return 0;
}
