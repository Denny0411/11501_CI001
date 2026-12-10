#include <iostream>
#include <vector>
#include <string>
#include <cmath>

using namespace std;

const double PI = acos(-1);

int main()
{
    int caseNum = 0;
    string line;

    cin >> caseNum;
    cin.ignore();
    getline(cin, line); // blank line
    while (caseNum--)
    {
        int rowNum = 0, colNum = 0;

        cin >> rowNum >> colNum;
        cin.ignore();
        vector< vector<char> > maze(rowNum + 1, vector<char>(colNum + 1) ); // recording maze from 1
        
        for (int row = 1; row <= rowNum; row++)
        {
            getline(cin, line);
            for(int col = 1; col <= colNum; col++)
            {
                maze.at(row).at(col) = line.at(col - 1);
                cout << maze[row][col]; // debug
            }
            cout << "\n"; // debug
        }

        int rowPos = 0, colPos = 0;

        // Initially the robot will be facing North
        int dirX = 0;
        int dirY = -1;
        int degree = 180;

        cin >> rowPos >> colPos;
        cin.ignore();
        while (getline(cin, line))
        {
            bool isQuit = false;
            for (int i = 0; i < line.size(); i++)
            {
                if (line.at(i) == 'R')
                {
                    degree += 90;
                }
                else if (line.at(i) == 'L')
                {
                    degree -= 90;
                }
                else if (line.at(i) == 'F')
                {
                    dirX = sin(degree * (PI / 180) );
                    dirY = cos(degree * (PI / 180) );
                    rowPos += dirY;
                    colPos += dirX;
                    if (maze.at(rowPos).at(colPos) == '*')
                    {
                        rowPos -= dirY;
                        colPos -= dirX;
                    }
                }
                else if (line.at(i) == 'Q')
                {
                    isQuit = true;
                    break;
                }
            }
            if (isQuit == true)
                break;
        }

        cout << rowPos << " " << colPos << " ";
        char orientation = ' ';
        if (dirX == 1)
            orientation = 'E';
        else if (dirX == -1)
            orientation = 'W';
        else if (dirY == 1)
            orientation = 'S';
        else if (dirY == -1)
            orientation = 'N';
        cout << orientation << "\n\n";
    }
}