#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

int main()
{
	int n;
	cin >> n;
	while (n--)
	{
		int r;
		cin >> r;
		vector<int> input(r);
		for (int i = 0; i < r; i++)
			cin >> input[i];

		sort(input.begin(), input.end());
		int mid = input[r / 2];
		int sum = 0;
		for (int i = 0; i < r; i++)
			sum += abs(mid - input[i]);
		cout << sum << "\n";
	}
}