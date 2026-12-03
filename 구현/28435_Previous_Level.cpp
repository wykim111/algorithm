/*
	< 구현 >

	1. 입력된 수의 구간 산정
		1-1. 구간 1 : 300 이상
		1-2. 구간 2 : 275 이상 300 미만
		1-3. 구간 3 : 250 이상 275 미만
		1-4. 구간 4 : 250 미만


*/


#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

int N;
vector<int> level_vt;

void input()
{
	cin >> N;

	for (int i = 0; i < N; i++)
	{
		int level;

		cin >> level;

		level_vt.push_back(level);

	}
}

int get_section(int level)
{
	if (level >= 300)
	{
		return 1;
	}
	else if (level >= 275 && level < 300)
	{
		return 2;
	}
	else if (level >= 250 && level < 275)
	{
		return 3;
	}
	

	return 4;
}

void solution()
{
	for (int i = 0; i < level_vt.size(); i++)
	{
		int level = level_vt[i];
		int section = get_section(level);


		cout << section << " ";
	}

	cout << '\n';
}


int main()
{
	input();
	solution();


	return 0;
}

