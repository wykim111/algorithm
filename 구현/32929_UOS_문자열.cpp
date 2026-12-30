/*
    < 구현 >

    1. 입력된 N에 대해 N-1로 변환(Zero based)
    2. 3으로 나누어 나머지에 해당하는 인덱스의 값을 출력.

*/

#include <iostream>
#include <algorithm>
#include <string>

using namespace std;

int N;
string mou_str = "UOS";

void input()
{
    cin >> N;
}

void solution()
{
    int temp_n = N-1;
    int remainder = temp_n % 3;

    cout <<mou_str.at(remainder) << '\n';

}

int main()
{
    input();
    solution();

    return 0;
}
