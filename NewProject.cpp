#include <cctype> // just for tolower() func, whole library just for one func crazy
#include <cstdlib>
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
void printToppings();
int inputValidation(int min, int max);
void mainsSelection(vector<OrderItem> &order);
vector<Topping> toppingSelection(const MenuItem &picked);
void sidesSelection(vector<OrderItem> &order);
void drinksSelection(vector<OrderItem> &order);

int main() {
  startUp();
  vector<OrderItem> order;
  mainsSelection(order);
  sidesSelection(order);
  drinksSelection(order);
  for (size_t i = 0; i < order.size(); i++)
    cout << order[i].name << endl;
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
    counter++;
  }
}

int inputValidation(int min, int max) {
  if (min > max) {
    min = min + max;
    max = min - max;
    min = min - max;
  }
  int option;
  while (!(cin >> option) || option > max || option < min) {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Please enter a value between " << min << " and " << max << " : ";
  }
  return option;
}

void mainsSelection(vector<OrderItem> &order) {
  int option;
  if (categories[Mains].items.empty()) {
    cout << "Sorry there are no available main meals currently.\n";
    exit(1);
  }
  do {
    cout << "\n\n====== MAIN MENU ======\n";
    printCategoryInfo(Mains);
    cout << "Please enter an main meal or 0 to leave: ";
    option = inputValidation(0, categories[Mains].items.size());
    if (option != 0) {
      int index = option - 1;
      OrderItem newItem;
      // picked is a reference to the picked item and its an alias to that
      // picked item
      const MenuItem &picked = categories[Mains].items[index];
      newItem.name = picked.name;
      newItem.price = picked.price;
      newItem.choosenToppings = toppingSelection(picked);
      order.push_back(newItem);
      cout << "\n\n" << newItem.name << " Added to order.";
    }
  } while (option != 0);
}

vector<Topping> toppingSelection(const MenuItem &picked) {
  vector<Topping> choosenToppings;
  if (picked.toppings.empty()) {
    cout << "\n\nNo avalible addition to this meal.\n\n";
    return choosenToppings;
  }

  int toppingCounter = 1;
  int option;
  do {
    int counter = 1;
    cout << "\n\n ==== Addition Menu ====\n";
    cout << "This is " << toppingCounter << " Addition.\n";
    for (const Topping t : picked.toppings) {
      cout << counter << ". Addition name: " << t.name << " | ";
      cout << "Addition price: " << t.price << endl;
      counter++;
    }
    cout << "Please enter an addition or 0 to leave: " << picked.toppings.size()
         << ": ";
    option = inputValidation(0, picked.toppings.size());
    if (option != 0) {
      int index = option - 1;
      choosenToppings.push_back(picked.toppings[index]);
      toppingCounter++;
    }
  } while (option != 0);
  return choosenToppings;
}

void sidesSelection(vector<OrderItem> &order) {
  if (categories[Sides].items.empty()) {
    cout << "Sorry there are no available sies currently.\n";
    exit(1);
  }
  int option;
  do {
    cout << "\n\n==== SIDE MENU ====\n";
    printCategoryInfo(Sides);
    cout << "Please enter a side option or 0 to leave: ";
    option = inputValidation(0, categories[Sides].items.size());
    if (option != 0) {
      int index = option - 1;
      const MenuItem &picked = categories[Sides].items[index];
      OrderItem newItem;
      newItem.name = picked.name;
      newItem.price = picked.price;
      order.push_back(newItem);
      cout << "\n\n" << newItem.name << " Added to order.";
    }
  } while (option != 0);
}

void drinksSelection(vector<OrderItem> &order) {
  if (categories[Drinks].items.empty()) {
    cout << "Sorry there are no available drinks currently.\n";
    exit(1);
  }
  int option;
  do {
    cout << "\n\n==== DRINKS MENU ====\n";
    printCategoryInfo(Drinks);
    cout << "Please enter drink or 0 to leave: ";
    option = inputValidation(0, categories[Drinks].items.size());
    if (option != 0) {
      int index = option - 1;
      const MenuItem &picked = categories[Drinks].items[index];
      OrderItem newItem;
      newItem.name = picked.name;
      newItem.price = picked.price;
      order.push_back(newItem);
      cout << newItem.name << " added to order.\n";
    }
  } while (option != 0);
}
