#include <iostream>
#include <string>
#include <sstream>
#include <map>

using namespace std;

int main()
{
	string input;
	string english, foreign;
	map<string, string> dict;
	while (getline(cin, input))
	{
		if (input == "")
			break;

		stringstream ss(input);
		ss >> english >> foreign;
		// dict.insert(fr, en);
		dict[foreign] = english;
	}

	// use fr find en
	while (cin >> foreign)
	{
		if (dict.count(foreign) > 0)
			cout << dict.at(foreign) << "\n";
		else
			cout << "eh\n";
	}
}