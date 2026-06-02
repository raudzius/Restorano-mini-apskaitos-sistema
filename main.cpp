#include <iostream>
#include <fstream>
using namespace std;

struct MenuItem
{
    string name;
    double price;
};

int main()
{
    string menuLine;
    ifstream menuFile("menu.txt");
    MenuItem menuList[9];

    if (menuFile.fail())
    {
        cout << "Failed to open file!" << endl;
        return 1;
    }

    int index = 0;
    getline(menuFile, menuLine);
    while (getline(menuFile, menuLine))
    {
        int lastSpaceIndex = menuLine.find_last_of(" \t");
        string nameWithSpaces = menuLine.substr(0, lastSpaceIndex);
        int lastSymbolIndex = nameWithSpaces.find_last_not_of(" \t");
        string name = nameWithSpaces.substr(0, lastSymbolIndex + 1);
        double price = stod(menuLine.substr(lastSpaceIndex));

        menuList[index].name = name;
        menuList[index].price = price;
        index++;
    }

    for (int i = 0; i < index; i++)
    {
        cout << menuList[i].name << endl;
        cout << menuList[i].price << endl;
    }
    menuFile.close();
    return 0;
}
