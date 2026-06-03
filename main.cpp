#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;
const int WIDTH = 40;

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

        cout << i + 1 << ". "
             << setw(WIDTH) << left << menuList[i].name
             << setw(8) << right << menuList[i].price
             << "€\n";
    }

    cout << "\n";
}

// Print receipt (screen + file)
void printCheck(MenuItem menuList[], int quantities[], int count)
{
    ofstream out("receipt.txt");

    double subtotal = 0;

    cout << "\nSaskaita:\n\n";
    out << "Saskaita:\n\n";

    cout << fixed << setprecision(2);
    out << fixed << setprecision(2);

    for (int i = 0; i < count; i++)
    {
        if (quantities[i] > 0)
        {
            double sum = quantities[i] * menuList[i].price;
            subtotal += sum;

            cout << quantities[i] << "x " << setw(WIDTH) << left << menuList[i].name << right << sum << "€\n";

            out << quantities[i] << "x " << setw(WIDTH) << left << menuList[i].name << right << sum << "€\n";
        }
    }
    cout << "\n";
    out << "\n";

    double pvm = subtotal * 0.21;
    double total = subtotal + pvm;

    cout << setw(WIDTH) << left << "Mokesciai (21%)" << setw(8) << right << pvm << "€\n";
    cout << setw(WIDTH) << left << "Galutine suma" << setw(8) << right << subtotal << "€\n";

    out << setw(WIDTH) << left << "Mokesciai (21%)" << setw(8) << right << pvm << "€\n";
    out << setw(WIDTH) << left << "Galutine suma" << setw(8) << right << subtotal << "€";

    out.close();
}

int main()
{
    MenuItem menuList[9];
    int chosenQuantities[9] = {0};
    int count = getData(menuList);

    cout << "Sveiki atvykę į restoraną „Niam Niam“\n\n";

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
    printCheck(menuList, chosenQuantities, count);
    return 0;
}
