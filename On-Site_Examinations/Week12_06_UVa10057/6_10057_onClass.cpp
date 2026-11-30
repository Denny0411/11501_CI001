#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main()
{
	unsigned int n;
	while (cin >> n)
	{
		vector<unsigned int> input(n);
		for (int i = 0; i < n; i++)
			cin >> input[i];

		sort(input.begin(), input.end());
		int A;
		int b = 0; //  how many numbers are there in the input that satisfy the property of A
		int c = 1; //  how many possible different integer values are there for A
		A = input[n / 2];
		if (n >= 2 && n % 2 == 0 && input[n / 2 - 1] < A)
		{
			A = input[n / 2 - 1];
			c = 2;
		}

		for (int i = 0; i < n; i++)
		{
			if (input[i] == A)
				b++;
		}
		//if (n >= 2 && n % 2 == 0 && input[n / 2 - 1] != A)
		//	c = 2;

		cout << A << " " << b << " " << c << "\n";
	}
}