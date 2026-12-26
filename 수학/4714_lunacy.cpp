/*
        < 수학 >

        1. 입력된 숫자 * (0.167)을 아래 포맷에 맞게 출력.
        Objects weighing 100.00 on Earth will weigh 16.70 on the moon.

*/


#include <iostream>
#include <algorithm>
#include <iomanip>

#include <cmath>

using namespace std;

double weight;
double conv_weight;

void input()
{
    cin >> weight;
}

void solution()
{
    conv_weight = weight * 0.167;
    cout << fixed << setprecision(2);
    cout << "Objects weighing " << weight << " on Earth will weigh " << conv_weight << " on the moon." << endl;
            //cin >> weight;
        
    
}

int main()
{
    while(true)
    {
        input();

        if(weight < 0)
        {
            break;
        }

        solution();
    }

    return 0;
}
