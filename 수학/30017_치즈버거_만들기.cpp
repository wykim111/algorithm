/*
        <  수학 >

        1. 패티와 치즈를 번갈아서 두어야 함.
            1-1. 패티 = 치즈 + 1개로 유지해야함.
        2. 패티와 치즈 중 최솟값을 구함.
            2-1. 패티가 치즈보다 적은 경우, 햄버거 크기 = 패티 + 치즈(패티 - 1) 크기 결정
            2-2. 패티가 치즈보다 많은 경우, 햄버거 크기 = 패티(치즈 + 1) + 치즈 크기 결정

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
    int ans = 0;


    if(A <= B)
    {
        ans = A + (A-1);
    }
    else if(A > B)
    {
        ans = B+1 + B;
    }
    

    cout << ans << '\n';
}

int main()
{
    input();
    solution();

    return 0;
}
