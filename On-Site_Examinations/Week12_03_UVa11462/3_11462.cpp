#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	unsigned long long int n;
	while (cin >> n && n != 0)
	{
		vector<int> input(n);
		for (int i = 0; i < n; i++)
		{
			cin >> input[i];
		}
		sort(input.begin(), input.end());
		for (int i = 0; i < n; i++)
		{
			cout << input[i] << " ";
			//cout << input.at(i);
			//if (i != i - 1)
			//	cout << " ";
		}
		cout << "\n";
	}
}