#include <iostream>
#include <vector>

using namespace std;
using LL = long long;

int main()
{
	int T = 0;
	cin >> T;
	for (int caseNum = 1; caseNum <= T; caseNum++)
	{
		char temp = ' ';
		int dim = 0;
		bool isSymmetric = true;
		cin >> temp >> temp >> dim;
		vector<vector<LL>> matrix(dim, vector<LL>(dim, 0));
		for (int row = 0; row < dim; row++)
		{
			for (int col = 0; col < dim; col++)
			{
				cin >> matrix[row][col];
				if (matrix[row][col] < 0)
					isSymmetric = false;
			}
		}

		for (int i = 0; i < dim; i++)
		{
			for (int j = 0; j < dim; j++)
			{
				if (matrix[i][j] != matrix[dim - i - 1][dim - j - 1])
				{
					isSymmetric = false;
					break;
				}
			}
			if (isSymmetric == false)
				break;
		}

		if (isSymmetric == true)
			cout << "Test #" << caseNum << ": Symmetric.\n";
		else
			cout << "Test #" << caseNum << ": Non-symmetric.\n";
	}
}