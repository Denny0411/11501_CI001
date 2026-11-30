#include <iostream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

bool isIncreasing(const vector<int>& input)
{
	for (int i = 0; i < input.size() - 1; i++)
	{
		if (input.at(i) > input.at(i + 1))
			return false;
	}
	return true;
}

bool isDecreasing(const vector<int>& input)
{
	for (int i = 0; i < input.size() - 1; i++)
	{
		if (input.at(i) < input.at(i + 1))
			return false;
	}
	return true;
}

int main()
{
	int N;
	cin >> N;
	cin.ignore();
	vector<string> order;
	while (N--)
	{
		int temp;
		string line;
		vector<int> input;

		getline(cin, line);
		stringstream ss(line);
		while (ss >> temp)
			input.push_back(temp);

		// determine order
		if (isIncreasing(input) == true || isDecreasing(input) == true)
			order.push_back("Ordered");
		else
			order.push_back("Unordered");
	}
	cout << "Lumberjacks:\n";
	for (auto& i : order)
		cout << i << "\n";
}