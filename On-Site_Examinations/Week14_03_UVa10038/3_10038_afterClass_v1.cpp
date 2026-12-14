#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

int main()
{
	int n;
	while (cin >> n)
	{
		vector<int> input(n);
		for (int i = 0; i < n; i++)
			cin >> input[i];

		// n 個數有 n - 1 個差值
		vector<int> differences(n - 1);
		for (int i = 0; i < n - 1; i++)
			differences[i] = abs(input[i] - input[i + 1]);

		sort(differences.begin(), differences.end());
		bool isJolly = true;
		for (int i = 0; i < n - 1; i++)
		{
			if ( (i + 1) != differences[i])
			{
				isJolly = false;
				break;
			}
		}
		if (isJolly == true)
			cout << "Jolly\n";
		else
			cout << "Not jolly\n";
	}
}