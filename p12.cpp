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
    item(string name, double price, int stock);
    ~item();
    void displayitem();
    void reduceStock();
    double getinprice();
    int getStock() { return stock; }
};

item::item(string itemname, double itemprice, int itemstock)
{
    name = itemname;
    price = itemprice;
    stock = itemstock;
}

item::~item()
{
}

double item::getinprice()
{
    return price;
}

void item::reduceStock()
{
    if (stock > 0)
    {
        stock--;
        cout << " Available STOCK for this item" << endl;
    }
    else
    {
        cout << "no stock for this item" << endl;
    }
}

void item::displayitem()
{
    cout << name << "." << price << "." << stock << endl;
}

int main()
{
    
    bool keppbuying = true;
    char again;
    int uesr_input;

    double money;
    vector<item> stocks;
    stocks.push_back(item("Coca Cola", 45, 2));
    stocks.push_back(item("Pepsi", 40, 5));
    stocks.push_back(item("Indian Masala Lays", 20, 10));
    stocks.push_back(item("Tomato Lays", 10, 4));
    stocks.push_back(item("Dairy Milk", 25, 1));
    stocks.push_back(item("KitKat", 30, 6));

    for (int i = 0; i < stocks.size(); i++)
    {
        cout << i + 1 << ". " << endl;
        stocks[i].displayitem();
    }
    cout << " ==select item== " << endl;
    cin >> uesr_input;
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int index = uesr_input - 1;
    if (index >= 0 && index < stocks.size() && stocks[index].getStock() > 0)
    {
        cout << " ==Enter the amout==  " << endl;
        cin >> money;
        if (money >= stocks[index].getinprice())
        {
            stocks[index].reduceStock();
            cout << "\n change returend: " << money - stocks[index].getinprice() << endl;
        }
        else
        {
            cout << "insufficient money" << endl;
        }
    }
    else
    {
        cout << "invalid item selection or out of stock" << endl;
    }

    cout << "== Do you want to buy something else? (y/n): ==";
    cin >> again;
    if (again == 'y' || again == 'Y')
    {
        keppbuying = true;
    }
    else
    {
        keppbuying = false;
    }
    cin >> uesr_input;
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
 
return 0;
}
// do
// {
// } while (uesr_input == 'Y' || uesr_input == 'Y');
// {
//     cout << "Do you want to buy something else? (y/n): " << endl;
// }