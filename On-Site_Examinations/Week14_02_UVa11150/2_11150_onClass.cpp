#include <iostream>

using namespace std;

int main()
{
	int N;
	int sum;
	while (cin >> N)
	{
		//if (N % 2 == 0)
		//{
		//	sum = N + N / 2;
		//}
		//else
		//{
		//	sum = N + (N - 1) / 2;
		//}
		sum = N + N / 2;
		cout << sum << endl;
	}
}