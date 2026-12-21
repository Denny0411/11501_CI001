#include <iostream>
#include <algorithm>

using namespace std;
using ULL = unsigned long long;

int main()
{
	int n = 0;
	cin >> n;
	while (n--)
	{
		ULL s = 0;
		ULL d = 0;
		ULL x = 0;
		ULL y = 0;
		bool flag = true;

		cin >> s >> d;
		//if (s < 0 || d < 0) // non-negative integers representing the sum and (absolute) difference between the two final scores
		//	flag = false;
		if (s < d) // result is negative
			flag = false;
		else if ((s + d) % 2 != 0 || (s - d) % 2 != 0) // not integer
			flag = false;
		else
		{
			x = (s + d) / 2;
			y = (s - d) / 2;
			// largest first
			if (x < y)
			{
				swap(x, y);
			}
		}

		if (flag == true)
			cout << x << " " << y << "\n";
		else
			cout << "impossible\n";
	}
}