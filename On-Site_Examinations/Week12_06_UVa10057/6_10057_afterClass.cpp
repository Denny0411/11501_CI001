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
		int c = 0; //  how many possible different integer values are there for A (these values need not be present in the input)
		
		if (n % 2 == 0)
		{
			A = input[n / 2 - 1];
			c = input[n / 2] - input[n / 2 - 1] + 1;
			for (int i = 0; i < n; i++)
			{
				if (input[n / 2 - 1] <= input[i] && input[i] <= input[n / 2])
					b++;
			}
		}
		else
		{
			A = input[n / 2];
			c = 1;
			for (int i = 0; i < n; i++)
			{
				if (input[i] == A)
					b++;
			}
		}

		cout << A << " " << b << " " << c << "\n";
	}
}