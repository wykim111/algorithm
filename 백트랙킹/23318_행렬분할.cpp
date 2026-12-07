/*
	< 백트래킹 - Subset, 누적합 >

	*  1-based index -> 왜냐하면 각 누적합을 구할 때, 0번째 행과 0번째 열에 대한 경계값을 적용하기 위해서
	*  row_subset와 col_subset에 적용된 경계 값을 가져올 때 특정 행 또는 열의 뒤를 가져온다는 의미임.

	1. 입력된 값에 대해 누적합 저장
		1-1. 누적합 저장
			 acc_sum[i][j] = acc_sum[i-1][j] + acc_sum[i][j-1] - acc_sum[i-1][j-1] + input_table[i][j];
	2. Row에 대한 부분집합 구성 (단, dep = 1 부터)

	void row_go(int dep, int row_subset, int pick_row_cnt)
	{
		// 가지치기 : pick_row_cnt + 현재 확정된 Row의 갯수 < A
		if(pick_row_cnt + (N - dep) < A)
		{
			return;
		}

		// base case
		if(pick_row_cnt == A)
		{
			// Column에 대한 부분집합 구성 (단, dep = 1 부터)
			col_go(1, row_subset, 0, 0);
			return;
		}

		if(dep == N)
		{
			return;
		}

		// dep번째 Row를 선택하지 않은 경우
		row_go(dep+1, row_subset, pick_row_cnt);

		// dep번째 Row를 선택한 경우
		row_go(dep+1, row_subset | (1 << dep), pick_row_cnt+1);
	}

	3. Column에 대한 부분집합 구성 (단, dep = 1 부터)
	void col_go(int dep, int row_subset, int col_subset, int pick_col_cnt)
	{
		// 가지치기 : pick_col_cnt + 현재 확정된 Column의 갯수 < B
		if(pick_col_cnt + (M - dep) < B)
		{
			return;
		}

		// base case
		if(pick_col_cnt == B)
		{
			// 선택된 Row와 Column에 대한 누적합 산출
			int sum = get_sum(row_subset, col_subset);

			// 최댓값중 최솟값 갱신
			ans = min(ans, sum);
			return;
		}

		if(dep == M)
		{
			return;
		}

		// dep번째 Column을 선택하지 않은 경우
		col_go(dep+1, row_subset, col_subset, pick_col_cnt);

		// dep번째 Column을 선택한 경우
		col_go(dep+1, row_subset, col_subset | (1 << dep), pick_col_cnt+1);
	}

	4. base case 산출 (누적합)
		4-1. row_subset와 col_subset에 적용된 경계 값을 가져옴
			4-1-1. row_vt에 row_subset에 적용된 경계 값을 가져옴 ({0, 자른 행들, N})
			4-1-2. col_vt에 col_subset에 적용된 경계 값을 가져옴 ({0, 자른 열들, M})
		4-2. 분할 된 블록 합 계산
			for(int i=1; i < row_vt.size(); i++)
			{
				block_sum = 0;
				for(int j=1; j < col_vt.size(); j++)
				{
					block_sum = acc_sum[row_vt[i]][col_vt[j]] - acc_sum[row_vt[i-1]][col_vt[j]] - acc_sum[row_vt[i]][col_vt[j-1]]
						+ acc_sum[row_vt[i-1]][col_vt[j-1]];
					max_block_sum = max(block_sum, max_block_sum);
				}

			}
		4-3. 최대값 갱신

	5. 최댓값 중 최솟값 갱신.

*/

#include <iostream>
#include <algorithm>
#include <vector>

#include <climits>
using namespace std;


int n, m, a, b;


int input_table[21][21];
int acc_sum[21][21];

int min_ans = INT_MAX;

void input()
{
	cin >> n >> m;
	cin >> a >> b;

	for (int i = 1; i <= n; i++)
	{
		for (int j = 1; j <= m; j++)
		{
			cin >> input_table[i][j];
			acc_sum[i][j] = acc_sum[i - 1][j] + acc_sum[i][j - 1] - acc_sum[i - 1][j - 1] + input_table[i][j];
		}
	}

#if 0
	cout << "======================================" << '\n';
	for (int i = 0; i <= n; i++)
	{
		for (int j = 0; j <= m; j++)
		{
			cout << acc_sum[i][j] << ' ';
		}
		cout << '\n';
	}
	cout << "======================================" << '\n';
#endif


}

int get_sum(int row_subset, int col_subset)
{
	vector<int> row_vt;
	vector<int> col_vt;


	// 행 Subset 추출
	row_vt.push_back(0);

	for (int i = 1; i < n; i++)
	{
		if (row_subset & (1 << i))
		{
			row_vt.push_back(i);
		}
	}
	row_vt.push_back(n);

	//열 Subset 추출
	col_vt.push_back(0);

	for (int i = 1; i < m; i++)
	{
		if (col_subset & (1 << i))
		{
			col_vt.push_back(i);
		}
	}
	col_vt.push_back(m);

#if 0
	cout << "row_vt : ";
	for (int i = 0; i < row_vt.size(); i++)
	{
		cout << row_vt[i] << ' ';
	}
	cout << '\n';
#endif


	int max_block_sum = 0;
	for (int i = 1; i < row_vt.size(); i++)
	{
		int block_sum = 0;
		for (int j = 1; j < col_vt.size(); j++)
		{
			block_sum = acc_sum[row_vt[i]][col_vt[j]] - acc_sum[row_vt[i - 1]][col_vt[j]] - acc_sum[row_vt[i]][col_vt[j - 1]]
				+ acc_sum[row_vt[i - 1]][col_vt[j - 1]];
			
			max_block_sum = max(block_sum, max_block_sum);
		}

	}

	//cout << "max_block_sum : " << max_block_sum << '\n';

	return max_block_sum;
}


void col_go(int dep, int row_subset, int col_subset, int pick_col_cnt)
{
	// 가지치기 : pick_col_cnt + 현재 확정된 Column의 갯수 < B
	if (pick_col_cnt + (m - dep) < b)
	{
		return;
	}

	// base case
	if (pick_col_cnt == b)
	{
		// 선택된 Row와 Column에 대한 누적합 산출
		int sum = get_sum(row_subset, col_subset);

		// 최댓값중 최솟값 갱신
		min_ans = min(min_ans, sum);
		return;
	}

	if (dep == m)
	{
		return;
	}

	// dep번째 Col를 선택하지 않은 경우
	col_go(dep + 1, row_subset, col_subset, pick_col_cnt);

	// dep번째 Col를 선택한 경우
	col_go(dep + 1, row_subset, col_subset | (1 << dep), pick_col_cnt + 1);

}

void row_go(int dep, int row_subset, int pick_row_cnt)
{
	// 가지치기 : pick_row_cnt + 현재 확정된 Row의 갯수 < A
	if (pick_row_cnt + (n - dep) < a)
	{
		return;
	}

	// base case
	if (pick_row_cnt == a)
	{
		// Column에 대한 부분집합 구성 (단, dep = 1 부터)
		col_go(1, row_subset, 0, 0);
		return;
	}

	if (dep == n)
	{
		return;
	}

	// dep번째 Row를 선택하지 않은 경우
	row_go(dep + 1, row_subset, pick_row_cnt);

	// dep번째 Row를 선택한 경우
	row_go(dep + 1, row_subset | (1 << dep), pick_row_cnt + 1);
}

void solution()
{
	row_go(1, 0, 0);

	cout << min_ans << '\n';
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	input();
	solution();

	return 0;
}
