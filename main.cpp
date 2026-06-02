#include <iostream>
#include <fstream>
using namespace std;

int main()
{
    string menuLine;
    ifstream menuFile("menu.txt");

    if (menuFile.fail())
    {
        cout << "Failed to open file!" << endl;
        return 1;
    }

    while (getline(menuFile, menuLine))
    {
        cout << menuLine << endl;
    }

    menuFile.close();
    return 0;
}
