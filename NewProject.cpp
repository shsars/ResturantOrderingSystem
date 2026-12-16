#include <cctype> // just for tolower() func, whole library just for one func crazy
#include <ctime> // to get the exact time of the order
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits> // to ignore a cin for numeric limits basically means to infinite and beyond
#include <sstream>
#include <string> // to use string class
#include <vector>
using namespace std;

enum CategoryIndex {
  Mains = 0,
  Sides = 1,
  Drinks = 2,
};
struct Topping {
  string name;
  float price = 0.0;
};

struct MenuItem {
  string name;
  float price = 0.0;
  vector<Topping> toppings;
};

struct OrderItem {
  string name;
  float price = 0.0;
  int quantity = 1;
  vector<Topping> choosenToppings;
};

struct Category {
  string name;
  string filename;
  vector<MenuItem> items;
};
vector<Category> categories = {
    {"Mains", "mains.txt"},
    {"Sides", "sides.txt"},
    {"Drinks", "drinks.txt"},
};

vector<MenuItem> loadCategory(const string &filename);

void startUp();
void printCategoryInfo(CategoryIndex i);
void mainsSelection(vector<OrderItem> &order);

int main() {
  startUp();
  vector<OrderItem> order;
  mainsSelection(order);
  return 0;
}

vector<MenuItem> loadCategory(const string &filename) {
  ifstream read(filename);
  if (!read.is_open()) {
    cout << "Couldn't open " << filename
         << " it either doesn't exist or program doesn't have the rights to "
            "access it.\n";
    exit(1);
  }
  string line;
  vector<MenuItem> items;
  while (getline(read, line)) {
    if (line.empty())
      continue;
    string name;
    string priceText;
    if (line[0] == '+') {
      stringstream ss(line);
      getline(ss, name, ',');
      getline(ss, priceText, ',');
      Topping topping;
      name = name.substr(1);
      topping.name = name;
      topping.price = stof(priceText);
      if (!items.empty())
        items.back().toppings.push_back(topping);
      continue;
    } else {
      stringstream ss(line);
      getline(ss, name, ',');
      getline(ss, priceText, ',');

      MenuItem item;
      item.name = name;
      item.price = stof(priceText);
      items.push_back(item);
    }
  }
  read.close();
  return items;
}

void startUp() {
  for (Category &c : categories) {
    c.items = loadCategory(c.filename);
  }
}

void printCategoryInfo(CategoryIndex i) {
  int counter = 1;
  for (MenuItem it : categories[i].items) {
    cout << counter << ". Name: " << it.name << " ";
    cout << "Price: " << it.price << " " << endl;
    cout << "Avalible additons: " << endl;
    for (int j = 0; j < it.toppings.size(); j++) {
      cout << "   + Name: " << it.toppings[j].name << " ";
      cout << "Price: " << it.toppings[j].price << endl;
    }
    counter++;
  }
}

void mainsSelection(vector<OrderItem> &order) {
  int option;
  do {
    printCategoryInfo(Mains);
    cout << "Please enter an main meal or 0 to leave: ";
    while (!(cin >> option) || option < 0 ||
           option > categories[Mains].items.size()) {
      cout << "Please enter an option between 0 to "
           << categories[Mains].items.size() << " : ";
    }
    if (option != 0) {
      int index = option - 1;
      OrderItem newItem;
      // picked is a reference to the picked item and its an alias to that
      // picked item
      const MenuItem &picked = categories[Mains].items[index];
      newItem.name = picked.name;
      newItem.price = picked.price;
      order.push_back(newItem);
    }
  } while (option != 0);
  for (size_t i = 0; i < order.size(); i++) {
    cout << order[i].name << endl;
  }
}
