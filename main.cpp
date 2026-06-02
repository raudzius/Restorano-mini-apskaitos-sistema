#include <iostream>
#include <fstream>
using namespace std;

struct MenuItem
{
    string name;
    double price;
};

int getData(MenuItem menuList[])
{
    string menuLine;
    ifstream menuFile("menu.txt");

    if (menuFile.fail())
    {
        cout << "Failed to open file!" << endl;
        return 0;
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
    menuFile.close();

    return index;
}

int main()
{
    MenuItem menuList[9];
    int count = getData(menuList);

    for (int i = 0; i < count; i++)
    {
        cout << menuList[i].name << endl;
        cout << menuList[i].price << endl;
    }
    return 0;
}
