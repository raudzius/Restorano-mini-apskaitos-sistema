#include <iostream>
#include <fstream>
#include <iomanip>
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
    getline(menuFile, menuLine); // skip header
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

void showMenu(MenuItem menuList[], int count)
{
    cout << fixed << setprecision(2); // display prices with 2 decimal points

    for (int i = 0; i < count; i++)
    {
        cout << i + 1 << ". " << setw(40) << left << menuList[i].name << " " << menuList[i].price << "€" << endl;
    }
}

int main()
{
    MenuItem menuList[9];
    int chosenQuantities[9] = {0};
    int count = getData(menuList);

    cout << "Sveiki atvykę į restoraną „Niam Niam“\n";

    showMenu(menuList, count);

    while (true)
    {
        int chosenDishNumber;
        cout << "Pasirinkite patiekalo numeri (0 - baigti): ";
        cin >> chosenDishNumber;

        if (chosenDishNumber == 0)
            break;

        if (chosenDishNumber < 1 || chosenDishNumber > count)
        {
            cout << "Neteisingas pasirinkimas!\n";
            continue;
        }

        int chosenQuantity;
        cout << "Kiekis: ";
        cin >> chosenQuantity;

        chosenQuantities[chosenDishNumber - 1] += chosenQuantity;
    }

    return 0;
}
