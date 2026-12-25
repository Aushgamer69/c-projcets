// vending machine

#include <iostream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

class item
{
private:
    string name;
    double price;
    int stock;

public:
    item(const string& name, double price, int stock);
    ~item();
    void displayItem();
    void reduceStock();
    double getPrice();
    int getStock() { return stock; }
};

item::item(const string& itemName, double itemPrice, int itemStock)
{
    name = itemName;
    price = itemPrice;
    stock = itemStock;
}

item::~item()
{
}

double item::getPrice()
{
    return price;
}

void item::reduceStock()
{
    if (stock > 0)
    {
        stock--;
        cout << "Available stock for this item." << endl;
    }
    else
    {
        cout << "No stock for this item." << endl;
    }
}

void item::displayItem()
{
    cout << name << "." << price << "." << stock << endl;
}

int main()
{
    bool keepBuying = true;
    char again;
    int userInput;

    double money;
    vector<item> stocks;
    stocks.push_back(item("Coca Cola", 45, 2));
    stocks.push_back(item("Pepsi", 40, 5));
    stocks.push_back(item("Indian Masala Lays", 20, 10));
    stocks.push_back(item("Tomato Lays", 10, 4));
    stocks.push_back(item("Dairy Milk", 25, 1));
    stocks.push_back(item("KitKat", 30, 6));

    while (keepBuying)
    {
        for (size_t i = 0; i < stocks.size(); i++)
        {
            cout << i + 1 << ". " << endl;
            stocks[i].displayItem();
        }

        cout << "== Select item == " << endl;
        cin >> userInput;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout<<" ==invalid input please select from 1 / 6 options== \n";
        }

        int index = userInput - 1;
        if (index >= 0 && static_cast<size_t>(index) < stocks.size() &&
            stocks[index].getStock() > 0)
        {
            cout << "== Enter the amount == " << endl;
            cin >> money;
            if (cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid amount." << endl;
            }
            else if (money >= stocks[index].getPrice())
            {
                stocks[index].reduceStock();
                cout << "\nChange returned: " << money - stocks[index].getPrice() << endl;
            }
            else
            {
                cout << "Insufficient money." << endl;
            }
        }
        else
        {
            cout<<" ==invalid input please select from 1 / 6 options== \n";
        }
        cout << "== Do you want to buy again (y/n)? == " << endl;

        cin >> again;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        keepBuying = (again == 'y' || again == 'Y');
    }
    return 0;
}
