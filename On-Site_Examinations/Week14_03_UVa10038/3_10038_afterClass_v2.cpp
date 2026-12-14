#include <iostream>
#include <vector>
#include <cmath>

using namespace std;
using LL = long long;

int main()
{
	int n;
	while (cin >> n)
	{
		vector<LL> input(n);
		for (int i = 0; i < n; i++)
			cin >> input[i];

		// n 個數有 n - 1 個差值
		vector<bool> seen(n, false);
		bool isJolly = true;
		LL currentDiff = 0;
		for (int i = 0; i < n - 1; i++)
		{
			currentDiff = abs(input[i] - input[i + 1]);
			if (currentDiff < 1 || currentDiff > n - 1) // 差值在範圍外
			{
				isJolly = false;
				break;
			}
			else if (seen[currentDiff] == true) // 已經出現過
			{
				isJolly = false;
				break;
			}
			else
				seen[currentDiff] = true;
		}

		if (isJolly == true)
			cout << "Jolly\n";
		else
			cout << "Not jolly\n";
	}
}