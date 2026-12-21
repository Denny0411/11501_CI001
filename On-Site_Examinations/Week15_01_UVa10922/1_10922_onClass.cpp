#include <iostream>
#include <string>

using namespace std;

int main()
{
	string line = "";
	int sumOfDigit = 0;
	bool isMulOf9 = true;
	int degree = 0;
	while (getline(cin, line) && line != "0")
	{
		sumOfDigit = 0;
		isMulOf9 = true;
		degree = 0;
		for (int i = 0; i < line.size(); i++)
		{
			sumOfDigit += static_cast<int>(line[i] - '0');
		}

		if (sumOfDigit % 9 == 0)
		{
			isMulOf9 = true;
			degree++;
			//int temp = sumOfDigit;
			while (sumOfDigit > 9)
			{
				degree++;
				// add digit
				int temp = 0;
				while (sumOfDigit > 0)
				{
					temp += sumOfDigit % 10;
					sumOfDigit /= 10;
				}
				sumOfDigit = temp;
			}
		}
		else
		{
			isMulOf9 = false;
		}

		if (isMulOf9 == true)
		{
			cout << line << " is a multiple of 9 and has 9-degree " << degree << ".\n";
		}
		else
		{
			cout << line << " is not a multiple of 9.\n";
		}
	}
}