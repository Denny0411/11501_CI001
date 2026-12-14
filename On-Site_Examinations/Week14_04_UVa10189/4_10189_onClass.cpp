#include <iostream>
#include <vector>

using namespace std;

int countMines(const vector<vector<char>>& field, int i, int j, int n, int m)
{
	int beginN = i >= 1 ? i - 1 : 0;
	int endN = i < n - 1 ? i + 1 : n - 1;
	int beginM = j >= 1 ? j - 1 : 0;
	int endM = j < m - 1 ? j + 1 : m - 1;
	int sum = 0;

	for (int i = beginN; i <= endN; i++)
	{
		for (int j = beginM; j <= endM; j++)
		{
			if (field[i][j] == '*')
				sum++;
		}
	}
	return sum;
}

int main()
{
	int n, m;
	int caseNum = 0;
	while (cin >> n >> m && (n != 0 && m != 0))
	{
		caseNum++;
		vector<vector<char>> field(n, vector<char>(m));
		for (int i = 0; i < n; i++)
		{
			for (int j = 0; j < m; j++)
			{
				cin >> field[i][j];
			}
		}

		cout << "Field #" << caseNum << ":\n";
		//vector<vector<int>> count(n, vector<int>(m, 0));
		for (int i = 0; i < n; i++)
		{
			for (int j = 0; j < m; j++)
			{
				//count[i][j] = countMines(field, i, j, n, m);
				if (field[i][j] == '*')
					cout << '*';
				else
					cout << countMines(field, i, j, n, m);
			}
			cout << "\n";
		}
		cout << "\n";
	}
}