/*
	< 백트래킹 - subset 알고리즘 >

	void go(dep):
	if dep == n이면:
		total ← 0
		for 각 소포의 총합 s in post_sum:
			if s == 1000:
				total += P
			else:
				total += s
		ans ← min(ans, total)
		return

	// 기존 소포에 현재 물건을 추가해보기
	for i = 0 ~ post_subset_vt.size() - 1:
		if post_sum[i] + weight_vt[dep] <= 1000:
			post_subset_vt[i]에 dep번째 물건 비트 표시 추가
			post_sum[i] += weight_vt[dep]

			go(dep + 1)

			post_sum[i] -= weight_vt[dep]
			post_subset_vt[i]에서 dep번째 물건 비트 표시 제거

	// 새로운 소포에 물건 넣는 경우
	post_subset_vt에 새 비트마스크 추가 (dep번째 물건만 포함)
	post_sum에 weight_vt[dep] 추가

	go(dep + 1)

	post_sum에서 마지막 요소 제거
	post_subset_vt에서 마지막 요소 제거




*/

#include <iostream>
#include <algorithm>
#include <vector>

#include <climits>
using namespace std;

int n, P;
vector<unsigned int> weight_vt;
vector<unsigned int> post_subset_vt;
vector<unsigned int> post_sum;

int ans = INT_MAX;

void go(int dep)
{
	if (dep == n)
	{
		int total = 0;
		for (int i = 0; i < post_sum.size(); i++)
		{
			if (post_sum[i] == 1000)
			{
				total += P;
			}
			else
			{
				total += post_sum[i];
			}
		}
		ans = min(ans, total);
		return;
	}

	for (int i = 0; i < post_subset_vt.size(); i++)
	{
		if (post_sum[i] + weight_vt[dep] <= 1000)
		{
			post_subset_vt[i] |= (1 << dep);
			post_sum[i] += weight_vt[dep];

			go(dep + 1);

			post_sum[i] -= weight_vt[dep];
			post_subset_vt[i] &= ~(1 << dep);
		}
	}

	// 새 소포 시작
	post_subset_vt.push_back(1 << dep);
	post_sum.push_back(weight_vt[dep]);
	go(dep + 1);
	post_sum.pop_back();
	post_subset_vt.pop_back();
}

void input()
{
	cin >> n >> P;
	weight_vt.resize(n);
	for (int i = 0; i < n; i++)
		cin >> weight_vt[i];
}

void solution()
{
	go(0);
	cout << ans << '\n';
}

int main()
{
	ios::sync_with_stdio(NULL);
	cin.tie(NULL); 
    cout.tie(NULL);

	input();
	solution();

	return 0;
}
