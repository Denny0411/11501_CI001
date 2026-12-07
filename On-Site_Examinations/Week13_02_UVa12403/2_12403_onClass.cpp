#include <iostream>
#include <string>

using namespace std;

int main()
{
	int caseNum = 0;
	string operation;
	int money = 0;
	int account = 0;
	cin >> caseNum;
	while (caseNum--)
	{
		cin >> operation;
		if (operation == "donate")
		{
			cin >> money;
			account += money;
		}
		else if (operation == "report")
		{
			cout << account << "\n";
		}
	}
}