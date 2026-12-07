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
        int countM = 0;
        int countF = 0;
		string temp;

		getline(cin, input);
		stringstream ss(input);
		while (ss >> temp)
		{
			if (temp == "MM")
            {
                countM += 2;
            }
			else if (temp == "MF")
			{	
                countM++;
                countF++;
            }
            else if (temp == "FM")
            {        
                countM++;
                countF++;
            }
			else if (temp == "FF")
			{	
                countF += 2;
            }
		}

		if (countM == countF && countM > 1 && countF > 1)
        {
            cout << "LOOP\n";
        }
        else
        {
            cout << "NO LOOP\n";
        }
	}
}