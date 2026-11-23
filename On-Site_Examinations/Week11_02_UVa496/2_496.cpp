#include <iostream>
#include <set>
#include <sstream>
#include <string>

using namespace std;

bool isDisjoint(const set<int>& A, const set<int>& B)
{
	for (int a : A)
	{
		auto search = B.find(a);
		if (search != B.end())
			return false;
	}
	return true;
}

int judge(const set<int>& A, const set<int>& B) // A.size() > B.size()
{
	int intersect = 0;
	for (int b : B)
	{
		auto search = A.find(b);
		if (search != A.end())
			intersect++;
	}
	if (intersect == B.size())
		return 0; // proper
	else if (intersect < B.size() && intersect > 0)
		return 1; // confused
	else
		return 2; // disjoint
}

int main()
{
	//stringstream ssA, ssB;
	string strA, strB;
	while (getline(cin, strA) && getline(cin, strB))
	{
		set<int> A, B;
		stringstream ssA(strA);
		int a;
		while (ssA >> a)
		{
			A.insert(a);
		}
		stringstream ssB(strB);
		int b;
		while (ssB >> b)
		{
			B.insert(b);
		}

		if (A == B)
		{
			cout << "A equals B\n";
		}
		else if (A.size() > B.size())
		{
			int caseNum = judge(A, B);
			if (caseNum == 0)
				cout << "B is a proper subset of A\n";
			else if (caseNum == 1)
				cout << "I'm confused!\n";
			else if (caseNum == 2)
				cout << "A and B are disjoint\n";
		}
		else if (B.size() > A.size())
		{
			int caseNum = judge(B, A);
			if (caseNum == 0)
				cout << "A is a proper subset of B\n";
			else if (caseNum == 1)
				cout << "I'm confused!\n";
			else if (caseNum == 2)
				cout << "A and B are disjoint\n";
		}
		else // A.size() == B.size()
		{
			// A has no elements in B: disjoint
			if (isDisjoint(A, B) == true)
				cout << "A and B are disjoint\n";
			else
				cout << "I'm confused!\n";
		}
	}
}
/*
1 2 3
3 4
I'm confused!
*/