/*
    < 수학 >

    1. 총 이동해야 할 거리를 구함 
        move = abs(3 - K)

        if(move > 0)
        {
            move *= -1;
        }
    2. start_index = M-1로 설정하여 Zero-based index로 접근
    3.  사람의 번호 출력
        3-1. 사람의 번호 = ((((start_index + move) % N) + N) % N)  + 1


*/

#include <iostream>

#include <cmath>
using namespace std;

int main()
{
    int N, M, K;
    cin >> N >> M >> K;

    int move = (K-3);
#if 0
    if(move > 0)
    {
        move *= -1;
    }
#endif
    int start_index = M-1;

    cout << ((((start_index + move) % N) + N) % N)  + 1 << endl;

    return 0;
}
