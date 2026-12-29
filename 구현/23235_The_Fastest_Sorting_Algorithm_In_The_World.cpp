/*
        < 구현 >

        1. N 및 N개의 정수를 입력 받음
        2. "Case N: Sorting... done!" 출력.


*/

#include <iostream>
//#include <algorithm>
//#include <vector>

using namespace std;

int N;

int main()
{
    int tc = 1;

    while(true)
    {
        //vector<int> num_vt;

        cin >> N;

        if(N == 0)
        {
            break;
        }

        
        for(int i=0;i<N;i++)
        {
            int num;

            cin >> num;
        }

        cout << "Case " << tc << ": Sorting... done!" << '\n';

        ++ tc;
    }

    return 0;
}
