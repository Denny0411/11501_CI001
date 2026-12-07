#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
	int N = 0;
	int caseNum = 0;
	while (cin >> N && N != 0)
	{
		cin.ignore();
		vector<string> output;
		caseNum++;
		
		
		while (N--)
		{
			string temp1, temp2;
			
			getline(cin, temp1);
			for (int i = 0; i < temp1.size(); i++)
			{
				if (temp1.at(i) == '"')
				{
					temp2.push_back('\\');
					temp2.push_back('"');
				}
				else
					temp2.push_back(temp1.at(i));
			}
			output.push_back(temp2);
		}

		cout << "Case " << caseNum << ":\n";
		cout << "#include<string.h>\n#include<stdio.h>\nint main()\n{\n";
		for (int i = 0; i < output.size(); i++)
		{
			cout << "printf(\"" << output[i] << "\\n\");\n";
		}
		cout << "printf(\"\\n\");\nreturn 0;\n}\n";
	}
}

/*
cout << "\n";
*/