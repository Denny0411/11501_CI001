#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
	string line = "";
	vector<string> input;
	int maxLeng = 0;
	while (getline(cin, line))
	{
		input.push_back(line);
		if (maxLeng < line.size())
			maxLeng = line.size();
	}
	for (int i = 0; i < maxLeng; i++)
	{
		input[i].resize(maxLeng, ' ');
		for (int j = 0; j < input.size(); j++)
		{
			cout << input[maxLeng - 1 - ][];
		}
		cout << "\n";
	}
}