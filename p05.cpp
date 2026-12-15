// # Library and Bookstore Management System (C++)

// A console-based C++ project practicing object-oriented programming, smart pointers, and input validation.

// ## Features
// - **Media & Book Classes:** Abstract `MediaItem` base class with a derived `book` class tracking stock quantity, availability, and stock adjustments.
// - **User Roles:** Abstract `user` base class with `patron` (book borrowing/returning) and `customer` (balance check and `makepurchase` validation).
// - **Inventory Management:** `inventoryManager` stores `std::shared_ptr<MediaItem>` items and supports searching by ISBN and listing inventory.
// - **Interactive CLI Menu (Options 1–7):** Add books, search by ISBN, borrow, return, buy, display all books, and exit, with `cin` error/buffer recovery.

// ## C++ Concepts Used
// - Inheritance and pure virtual `display()` functions
// - `std::shared_ptr` and `std::make_shared` for shared ownership
// - `std::dynamic_pointer_cast` to access `book`-specific operations from `MediaItem` pointers
// - Input validation for invalid types and negative price/stock values

// ## Build and Run
// ```bash
// g++ -std=c++17 -Wall -Wextra main.cpp -o library_system
// ./library_system
// Library and Bookstore Management System
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <limits>
using namespace std;

class MediaItem
{
private:
  string title;
  string author;
  string isbn;
  double price;

public:
  MediaItem(string t, string a, string i, double p)
  {
    title = t;
    author = a;
    isbn = i;
    price = p;
  }
  virtual ~MediaItem() = default;
  string getTtitle() const
  {
    return title;
  }
  string getauthor() const
  {
    return author;
  }
  string getisbn() const
  {
    return isbn;
  }
  double getprice() const
  {
    return price;
  }
  virtual void display() const = 0;
};

class book : public MediaItem
{
private:
  int stockquanity;
  bool isBorrowed;

public:
  book(string t, string a, string i, double p, int stock)
      : MediaItem(t, a, i, p)
  {
    stockquanity = stock;
    isBorrowed = false;
  }
  void display() const override
  {
    cout << "title" << getTtitle() << " Author "
         << getauthor() << "isbn" << getisbn() << " price "
         << getprice() << " stock " << stockquanity << endl;
  }
  bool checkavilability() const
  {
    return stockquanity > 0 && !isBorrowed;
  }
  void adjuststock(int amount)
  {

    stockquanity += amount;
  }
};

class user
{
private:
  int userid;
  string name;

public:
  user(int u1, string n1)
  {
    userid = u1;
    name = n1;
  }
  virtual void display() const = 0;
  virtual ~user() = default;
};

class patron : public user
{
private:
  vector<string> borrowedIsbn;

public:
  patron(int u1, string n1) : user(u1, n1) {}
  void borrowBook(const string &isbn)
  {
    borrowedIsbn.push_back(isbn);
  }
  void returnBook(const string &isbn)
  {
    borrowedIsbn.erase(remove(borrowedIsbn.begin(), borrowedIsbn.end(), isbn), borrowedIsbn.end());
  }
  void display() const override
  {
    cout << "patron Account" << endl;
  }
};

class customer : public user
{
private:
  double accountBalance;

public:
  customer(int u1, string n1, double balance) : user(u1, n1)
  {
    accountBalance = balance;
  }

  bool makepurchase(double amount)
  {
    if (amount < 0 || amount > accountBalance)
    {
      return false;
    }
    accountBalance -= amount;
    return true;
  }
  void display() const override
  {
    cout << "customer balance : $ " << accountBalance << endl;
  }
};

class inventoryManager
{
private:
  vector<shared_ptr<MediaItem>> inventory;

public:
  void addItem(shared_ptr<MediaItem> item)
  {
    inventory.push_back(item);
  }
  void removeItem(const string &targetisbn)
  {
    inventory.erase(
        remove_if(inventory.begin(), inventory.end(),
                  [&targetisbn](const shared_ptr<MediaItem> &item)
                  {
                    return item->getisbn() == targetisbn;
                  }),
        inventory.end());
  }
  shared_ptr<MediaItem> searchByIsbn(const string &isbn) const
  {
    for (const auto &item : inventory)
    {
      if (item->getisbn() == isbn)
      {
        return item;
      }
    }
    return nullptr;
  }
  void display() const
  {
    for (const auto &item : inventory)
    {
      item->display();
    }
  }
};

int main()
{
  inventoryManager manager;
  int choice = 0;
  patron currentPatron(1, "Ayush");
  customer currentCustomer(2, "Guest", 5000.0);
  do
  {
    cout << "\n===================================\n";
    cout << "  LIBRARY & BOOKSTORE SYSTEM     \n";
    cout << "\n===================================\n";
    cout << "1. Add a books\n ";
    cout << "2. search book by isbn \n";
    cout << "3. borrowing a book \n";
    cout << "4. returnBook \n";
    cout << "5. Buy the book \n";
    cout << "6. display all books\n";
    cout << "7. exit\n";
    cout << " Enter choice : ";
    cin >> choice;
    if (cin.fail())
    {
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << " ==Invalid choice== " << endl;
      continue;
    }
    if (choice < 1 || choice > 7)
    {
      cout << "Invalid choice. Please pick 1 through 7\n";
      continue;
    }
    if (choice == 1)
    {
      string t, a, i;
      double p;
      int stock;
      cout << " Enter the Title ";
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      getline(cin, t);
      cout << " Enter the author ";
      getline(cin, a);
      cout << " Enter isbn ";
      cin >> i;
      if (cin.fail())
      {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << " ==Invalid price== " << endl;
        continue;
      }

      cout << " Enter price ";
      cin >> p;
      if (cin.fail() || p < 0)
      {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << " ==Invalid price== " << endl;
        continue;
      }

      cout << " Enter Stock Quantity ";
      cin >> stock;
      if (cin.fail() || stock < 0)
      {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << " ==Invalid stock== " << endl;
        continue;
      }

      auto newbooks = make_shared<book>(t, a, i, p, stock);
      manager.addItem(newbooks);
      cout << "\n[Success] book added to the system! " << endl;
    }

    else if (choice == 2)
    {
      string searchisbn;
      cout << "Enter Isbn to srarch ";
      cin >> searchisbn;

      auto found = manager.searchByIsbn(searchisbn);
      if (found)
      {
        cout << "\n--[book found]: \n";
        found->display();
      }
      else
      {
        cout << "\n[error] book was not founeded " << endl;
      }
    }
    else if (choice == 3)
    {
      string isbn;
      cout << "Enter ISBN to borrow: ";
      cin >> isbn;
      auto found = manager.searchByIsbn(isbn);
      auto bookPtr = dynamic_pointer_cast<book>(found);
      if (bookPtr && bookPtr->checkavilability())
      {
        bookPtr->adjuststock(-1);
        currentPatron.borrowBook(isbn);
        cout << "[Success] Book borrowed.\n";
      }
      else
      {
        cout << "[Error] Book not found or unavailable.\n";
      }
    }
    else if (choice == 4)
    {
      string isbn;
      cout << "Enter ISBN to return: ";
      cin >> isbn;
      auto found = manager.searchByIsbn(isbn);
      auto bookPtr = dynamic_pointer_cast<book>(found);
      if (bookPtr)
      {
        currentPatron.returnBook(isbn);
        bookPtr->adjuststock(1);
        cout << "[Success] Book returned.\n";
      }
      else
      {
        cout << "[Error] Book not found in inventory.\n";
      }
    }
    else if (choice == 5)
    {
      string isbn;
      cout << "Enter ISBN to buy: ";
      cin >> isbn;
      auto found = manager.searchByIsbn(isbn);
      auto bookPtr = dynamic_pointer_cast<book>(found);
      if (bookPtr && bookPtr->checkavilability())
      {
        if (currentCustomer.makepurchase(bookPtr->getprice()))
        {
          bookPtr->adjuststock(-1);
          cout << "[Success] Book purchased.\n";
        }
        else
        {
          cout << "[Error] Insufficient balance or invalid price.\n";
        }
      }
      else
      {
        cout << "[Error] Book not found or out of stock.\n";
      }
    }
    else if (choice == 6)
    {
      cout << "\n--- Current Inventory ---\n";
      manager.display();
    }

  } while (choice != 7);
  {
    cout << "Exiting system goodbye" << endl;
  }

  return 0;
}
