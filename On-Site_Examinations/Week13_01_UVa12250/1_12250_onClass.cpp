#include <iostream>
#include <string>

using namespace std;

int main()
{
	string input;
	int caseNum = 0;
	while (cin >> input && input != "#")
	{
		caseNum++;
		if (input == "HELLO")
			cout << "Case " << caseNum << ": " << "ENGLISH\n";
		else if (input == "HOLA")
			cout << "Case " << caseNum << ": " << "SPANISH\n";
		else if (input == "HALLO")
			cout << "Case " << caseNum << ": " << "GERMAN\n";
		else if (input == "BONJOUR")
			cout << "Case " << caseNum << ": " << "FRENCH\n";
		else if (input == "CIAO")
			cout << "Case " << caseNum << ": " << "ITALIAN\n";
		else if (input == "ZDRAVSTVUJTE")
			cout << "Case " << caseNum << ": " << "RUSSIAN\n";
		else
			cout << "Case " << caseNum << ": " << "UNKNOWN\n";
	}
}