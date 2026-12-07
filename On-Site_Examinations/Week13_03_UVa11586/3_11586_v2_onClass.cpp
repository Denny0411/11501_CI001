#include <iostream>
#include <string>
#include <sstream>

using namespace std;

int main()
{
	int caseNum = 0;
	string input;

	cin >> caseNum;
	cin.ignore();
	while (caseNum--)
	{
		int MM = 0;
		int MF = 0;
		int FF = 0;
		string temp;

		getline(cin, input);
		stringstream ss(input);
		while (ss >> temp)
		{
			if (temp == "MM")
				MM++;
			else if (temp == "MF")
				MF++;
			else if (temp == "FF")
				FF++;
		}

		if (MM != FF)
		{
			if (MM == FF + MF)
				cout << "LOOP\n";
			else if (FF == MM + MF)
				cout << "LOOP\n";
			else
				cout << "NO LOOP\n";
		}
		else
			cout << "LOOP\n";
	}
}