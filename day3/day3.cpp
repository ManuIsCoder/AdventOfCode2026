#include <iostream>
#include <string>
#include <fstream> //Para leer archivos
#include <vector> //Para listas dinamicas
using namespace std;

int countSquares(string filename)
{
    ifstream inFile(filename);

    if (!inFile.is_open())
    {
        cout << "\nERROR: File not found" << endl;
        return -1;
    }

    vector<vector<char>> forest;
    forest.emplace_back();

    char c;
    while(inFile.get(c))
    {
        if(c == '\n')
        {
            forest.emplace_back();
            continue;
        }
        forest.back().push_back(c);
    }
    inFile.close();
    cout << "Todo bien3" <<endl;

    int sqSize = 1;
    int sqCount = 0;
    while(sqSize < forest.size())
    {
        for(int x=0; x<forest.size()-sqSize;x++)
        {
            for(int y=0; y<forest.size()-sqSize;y++)
            {
                if(forest[x][y]=='#' && forest[x+sqSize][y]=='#' && forest[x][y+sqSize]=='#' && forest[x+sqSize][y+sqSize]=='#')
                {
                    sqCount++;
                }
            }
        }
        sqSize++;
    }
    cout << "Todo bien4" <<endl;
    return sqCount;

}


int countSquaresRotation(string filename)
{
    ifstream inFile(filename);

    if (!inFile.is_open())
    {
        cout << "\nERROR: File not found" << endl;
        return -1;
    }

    vector<vector<char>> forest;
    forest.emplace_back();

    char c;
    while(inFile.get(c))
    {
        if(c == '\n')
        {
            forest.emplace_back();
            continue;
        }
        forest.back().push_back(c);
    }
    inFile.close();

    int sqSize = 1;
    int sqCount = 0;
    while(sqSize < forest.size())
    {
        for(int r=0; r<sqSize;r++){
            for(int x=0; x<forest.size()-sqSize;x++)
            {
                for(int y=0; y<forest.size()-sqSize;y++)
                {
                    if(forest[x+r][y]=='#' && forest[x+sqSize][y+r]=='#' && forest[x][y+sqSize-r]=='#' && forest[x+sqSize-r][y+sqSize]=='#')
                    {
                        sqCount++;
                    }
                }
            }
        }
        sqSize++;
    }
    return sqCount;

}

int main()
{
    string filename;
    cout << "Write the name of the file: ";
    cin >> filename;
    int squares = countSquares(filename);
    cout << "The number of squares is: " <<squares<<endl;
    int rotateSquare = countSquaresRotation(filename);
    cout << "The number of squares with possible rotation is: " <<rotateSquare<<endl; 
    return 0;
}