/*
        < 구현 >

        1. 해당 투표에서 찬성이 반대보다 많으면 투표가 통과된다. 반대가 찬성보다 많거나, 반대와 찬성의 수가 동일하다면 투표는 통과되지 않는다. 
        2. 기권한 사람이 재학생의 절반 이상이라면 찬성과 반대의 수와 관계없이 항상 투표는 무효 처리된다.
        3. 투표가 통과되었으면 APPROVED, 통과되지 않았으면 REJECTED, 무효 처리되었으면 INVALID를 출력
*/


#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int N;
vector<int> vote_vt;

int agree_count = 0;
int disagree_count = 0;
int abstain_count = 0;

void input()
{
        cin >> N;

        for(int i=0; i < N; i++)
        {
                int vote;
                cin >> vote;

                if(vote == 1)
                {
                        agree_count++;
                }
                else if(vote == -1)
                {
                        disagree_count++;
                }
                else
                {
                        abstain_count++;
                }
        }
}

void solution()
{
        if(abstain_count >= (N+1)/2)
        {
                cout << "INVALID" << endl;
        }
        else
        {
                if(agree_count > disagree_count)
                {
                        cout << "APPROVED" << endl;
                }
                else
                {
                        cout << "REJECTED" << endl;
                }
        }
}

int main()
{
        input();
        solution();

        return 0;
}
