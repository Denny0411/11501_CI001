#include <iostream>
#include <string>

using namespace std;

int main()
{
	int caseNum = 0;
	string input;

	cin >> caseNum;
	cin.ignore();
	while (caseNum--)
	{
		int m = 0;
		int f = 0;

		getline(cin, input);

		for (int i = 0; i < input.size(); i++)
		{
			if (input[i] == 'M')
				m++;
			else if (input[i] == 'F')
				f++;
		}

		if (m % 2 == 0 && f % 2 == 0)
			cout << "LOOP\n";
		else
			cout << "NO LOOP\n";
	}
}