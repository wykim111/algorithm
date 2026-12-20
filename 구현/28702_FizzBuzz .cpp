/*
        < 구현 >

    1. 마지막 인덱스에 저장된 문자열 중 숫자 타입을 탐색.
    2. 탐색한 인덱스가 어디에 있는지 체크하여 숫자 유추.
        2-1. 0번쨰 인덱스인 경우 : 현재 숫자 + 3
        2-2. 1번쨰 인덱스인 경우 : 현재 숫자 + 2
        2-3. 2번쨰 인덱스인 경우 : 현재 숫자 + 1
    3. 유추한 숫자에 대한 조건 출력
        3-1. 유추한 숫자가 3의 배수이면서 5의 배수인 경우 "FizzBuzz" 
        3-2. 유추한 숫자가 3의 배수이지만 5의 배수가 아닌 경우 "Fizz"
        3-3. 유추한 숫자가 3의 배수가 아니면서 5의 배수인 경우 "Buzz"
        3-4. 유추한 숫자가 3의 배수도 아니고 5의 배수도 아닌 경우 i 그대로 출력
*/

#include <iostream>
#include <algorithm>
#include <string>

#include <cstring>
using namespace std;

string input_str[3];
int num_search_index = -1;

void input()
{
    cin >> input_str[0];
    cin >> input_str[1];
    cin >> input_str[2];
}

bool is_digit(int idx)
{
    bool flag = true;

    for(int i=0;i<input_str[idx].size();i++)
    {
        if(input_str[idx][i] < '0' || input_str[idx][i] > '9')
        {
            flag = false;

            break;
        }
    }

    return flag;
}

void solution()
{
    string ans = "";

    for(int i=0;i<3;i++)
    {
        if(is_digit(i) == true)
        {
            num_search_index = i;
        }
    }

    int conv_num = stod(input_str[num_search_index]);

    if(num_search_index == 0)
    {
        conv_num += 3;
    }
    else if(num_search_index == 1)
    {
        conv_num += 2;
    }
    else if(num_search_index == 2)
    {
        conv_num += 1;
    }

    if((conv_num % 3 == 0) && (conv_num % 5 == 0))
    {
        ans = "FizzBuzz";
    }
    else if((conv_num % 3 == 0) && (conv_num % 5 != 0))
    {
        ans = "Fizz";
    }
    else if((conv_num % 3 != 0) && (conv_num % 5 == 0))
    {
        ans = "Buzz";
    }
    else
    {
        ans = to_string(conv_num);
    }

    cout << ans << '\n';
}

int main()
{
    input();
    solution();

    return 0;
}
