#include <iostream>
#include <fstream>
using namespace std;

struct menuItem
{
    string menuItem;
    double price;
};

int main()
{
    string menuLine;
    ifstream menuFile("menu.txt");

    if (menuFile.fail())
    {
        cout << "Failed to open file!" << endl;
        return 1;
    }

    getline(menuFile, menuLine);
    while (getline(menuFile, menuLine))
    {

        int lastSpaceIndex = menuLine.find_last_of(" \t");
        string nameWithSpaces = menuLine.substr(0, lastSpaceIndex);
        int lastSymbolIndex = nameWithSpaces.find_last_not_of(" \t");
        string name = nameWithSpaces.substr(0, lastSymbolIndex + 1);
        double price = stod(menuLine.substr(lastSpaceIndex));

        cout << name << endl;
        cout << price << endl;
    }

    menuFile.close();
    return 0;
}
