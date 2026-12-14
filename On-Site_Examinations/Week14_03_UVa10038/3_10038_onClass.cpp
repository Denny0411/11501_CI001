#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

int main()
{
	int n;
	while (cin >> n)
	{
		vector<int> input(n);
		for (int i = 0; i < n; i++)
			cin >> input[i];

		int nowAbs = 0;
		int nextAbs = 0;
		bool isJolly = true;
		
		if (n > 2)
		{
			for (int i = 0; i < n - 2; i++)
			{
				nowAbs = abs(input[i] - input[i + 1]);
				nextAbs = abs(input[i + 1] - input[i + 2]);
				if (nowAbs - nextAbs != 1)
				{
					isJolly = false;
					break;
				}
			}
		}
		else
			isJolly = false;

		if (isJolly == true)
			cout << "Jolly\n";
		else
			cout << "Not jolly\n";
	}
}