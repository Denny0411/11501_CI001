#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main()
{
	int T = 0;
	cin >> T;
	while (T--)
	{
		int n = 0;
		int p = 0;
		cin >> n;
		vector<int> q;
		while (n--)
		{
			string instruction;
			//cin.ignore();
			//getline(cin, instruction);
			cin >> instruction;
			if (instruction == "LEFT")
			{
				p--;
				q.push_back(-1);
			}
			else if (instruction == "RIGHT")
			{
				p++;
				q.push_back(1);
			}
			else
			{
				string temp;
				int i;
				cin >> temp >> i;
				p += q.at(i - 1);
				q.push_back(q.at(i - 1));
			}
		}
		cout << p << "\n";
	}
}