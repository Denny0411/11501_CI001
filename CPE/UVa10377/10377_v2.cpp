#include <iostream>
#include <vector>
#include <string>

using namespace std;

bool isRowColValid(int rowNum, int colNum, int rowPos, int colPos)
{
    if (rowPos < 1 || rowPos > rowNum)
        return false;
    else if (colPos < 1 || colPos > colNum)
        return false;
    return true;
}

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
            }
        }

        int rowPos = 0, colPos = 0;
        int nextRow = 0, nextCol = 0;
        cin >> rowPos >> colPos;

        // Initially the robot will be facing North
        char dChar[4] = {'N', 'E', 'S', 'W'};
        int dRow[4] = {-1, 0, 1, 0};
        int dCol[4] = {0, 1, 0, -1};
        int dIndex = 0;

        while (getline(cin, line))
        {
            bool isQuit = false;
            for (int i = 0; i < line.size(); i++)
            {
                if (line.at(i) == 'Q')
                {
                    isQuit = true;
                    break;
                }
                else if (line.at(i) == 'R')
                {
                    dIndex = (dIndex + 1) % 4;
                }
                else if (line.at(i) == 'L')
                {
                    // 「左轉 1 次」等價於「右轉 3 次」
                    dIndex = (dIndex + 3) % 4;
                }
                else if (line.at(i) == 'F')
                {
                    nextRow = rowPos + dRow[dIndex];
                    nextCol = colPos + dCol[dIndex];
                    if (isRowColValid(rowNum, colNum, nextRow, nextCol) == true && maze.at(nextRow).at(nextCol) != '*')
                    {
                        rowPos = nextRow;
                        colPos = nextCol;
                    }
                }
            }
            if (isQuit == true)
                break;
        }

        cout << rowPos << " " << colPos << " " << dChar[dIndex] << "\n";
        if (caseNum > 0)
            cout << "\n";
    }
}