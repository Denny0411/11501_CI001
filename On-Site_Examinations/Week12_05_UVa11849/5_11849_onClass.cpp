#include <iostream>
#include <map>
#include <algorithm>

using namespace std;

int main()
{
	int a, b;
	while (cin >> a >> b && a != 0 && b != 0)
	{
		map<int, int> jack;
		map<int, int> jill;
		int input;
		for (int i = 0; i < a; i++)
		{
			cin >> input;
			jack[input]++;
		}
		for (int i = 0; i < b; i++)
		{
			cin >> input;
			jill[input]++;
		}

		int sum = 0;
		for (auto i : jack)
		{
			if (jill.count(i.first) > 0)
				sum += min(i.second, jill.at(i.first));
		}
		cout << sum << "\n";
	}
}