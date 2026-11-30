#include <iostream>
#include <vector>

using namespace std;

int main()
{
	int T;
	cin >> T;
	for (int i = 1; i <= T; i++)
	{
		int N;
		cin >> N;
		vector<int> input(N);
		for (int j = 0; j < N; j++)
			cin >> input.at(j);

		cout << "Case " << i << ": " << input.at(N / 2) << "\n";
	}
}