#include <iostream>

using namespace std;

int main()
{
	int N;
	int M, D;
	int months[13] = {
		0,
		31,
		28,
		31,
		30,
		31,
		30,
		31,
		31,
		30,
		31,
		30,
		31
	};
	cin >> N;
	while (N--)
	{
		int sum = 0;
		cin >> M >> D;

		for (int m = 1; m < M; m++)
		{
			sum += months[m];
		}
		sum += D;

		// Jan 1: Saturday: index 6
		int outputDay = (6 + sum - 1) % 7;
		if (outputDay == 0)
		{
			cout << "Sunday\n";
		}
		else if (outputDay == 1)
		{
			cout << "Monday\n";
		}
		else if (outputDay == 2)
		{
			cout << "Tuesday\n";
		}
		else if (outputDay == 3)
		{
			cout << "Wednesday\n";
		}
		else if (outputDay == 4)
		{
			cout << "Thursday\n";
		}
		else if (outputDay == 5)
		{
			cout << "Friday\n";
		}
		else if (outputDay == 6)
		{
			cout << "Saturday\n";
		}
	}
}