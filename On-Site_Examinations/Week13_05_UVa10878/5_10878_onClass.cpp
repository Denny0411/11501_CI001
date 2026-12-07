#include <iostream>
#include <string>

using namespace std;

int main()
{
	string input;
	int line = 0;
	string output;
	while (getline(cin, input))
	{
		if (input == "___________")
			line++;
		else if (input == "| o   .  o|")
			output.push_back('A');
		else if (input == "|  o  .   |")
			output.push_back(' ');
		else if (input == "| ooo .  o|")
			output.push_back('q');
		else if (input == "| ooo .o o|")
			output.push_back('u');
		else if (input == "| oo o.  o|")
			output.push_back('i');
		else if (input == "| oo  . oo|")
			output.push_back('c');
		else if (input == "| oo o. oo|")
			output.push_back('k');
		else if (input == "| oo  . o |")
			output.push_back('b');
		else if (input == "| ooo . o |")
			output.push_back('r');
		else if (input == "| oo o.ooo|")
			output.push_back('o');
		else if (input == "| ooo .ooo|")
			output.push_back('w');
		else if (input == "| oo o.oo |")
			output.push_back('n');
		else if (input == "| oo  .oo |")
			output.push_back('f');
		else if (input == "| oooo.   |")
			output.push_back('x');
		else if (input == "| oo o. o |")
			output.push_back('j');
		else if (input == "| ooo .o o|")
			output.push_back('u');
		else if (input == "| oo o.o o|")
			output.push_back('m');
		else if (input == "| ooo .   |")
			output.push_back('p');
		else if (input == "| ooo . oo|")
			output.push_back('s');
		else if (input == "| ooo .oo |")
			output.push_back('v');
		else if (input == "| oo  .o o|" || input == "| oo .o o |")
			output.push_back('e');
		else if (input == "| ooo .o  |")
			output.push_back('t');
		else if (input == "| oo o.   |")
			output.push_back('h');
		else if (input == "| oo o.o  |")
			output.push_back('l');
		else if (input == "| oo  .  o|")
			output.push_back('a');
		else if (input == "| oooo. o |")
			output.push_back('z');
		else if (input == "| oooo.  o|")
			output.push_back('y');
		else if (input == "| oo  .o  |")
			output.push_back('d');
		else if (input == "| oo  .ooo|")
			output.push_back('g');
		else if (input == "|  o o.oo |")
			output.push_back('.');
		else if (input == "|    o. o |")
			output.push_back('\n');

		if (line == 2)
			break;
	}
	cout << output;
}
/*
else if (input == "")
	output.push_back('');
	
| ooo .o  | t
| oo o.   | h
| oo .o o | e
*/