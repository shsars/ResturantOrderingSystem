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
  int category;
  int originalIndex;
};

struct Category {
  string name;
  string filename;
  vector<MenuItem> items;
};
// Main vecotr
vector<Category> categories = {
    {"Mains", "mains.txt"},
    {"Sides", "sides.txt"},
    {"Drinks", "drinks.txt"},
};
// start up and load
vector<MenuItem> loadCategory(const string &filename);
void startUp();
void updateCategory(const string &filename, const int index);
void updateCategories();
// print info
void printMainMenu();
void printCategoryInfo(int i);
void printToppings(const vector<Topping> &toppings);
void printOrder(vector<OrderItem> &order);
// input valid
int inputValidation(int min, int max);
// Selection screens
void Selection(vector<OrderItem> &order, int category);
vector<Topping> toppingSelection(const MenuItem &picked);
// Order Modification
void modifyOrderMenu(vector<OrderItem> &order);
void modifyItem(vector<OrderItem> &order, int index);
void modifyItemQuantity(vector<OrderItem> &order, int index);
void modifyItemTopping(vector<OrderItem> &order, int index);
void modifyItemAddTop(vector<OrderItem> &order, int index);
void modifyDelTop(vector<OrderItem> &order, int index);
void modifyDelMeal(vector<OrderItem> &order, int index);

void saveOrder(vector<OrderItem> &order);
int getNextOrderNumber();
float orderItemPrice(vector<OrderItem> &order, int index);

// Admin menu
void login();
void changeLogin();
void adminMenu();
void editCategoryMenu(int categoryIndex);
void editCategoryAddItem(int categoryIndex);

void editCategories();
void editCategory(int index);
void editCategoryItem(int categoryIndex, int index);
void editCategoryItemName(int categoryIndex, int index);
void editCategoryItemToppings(int categoryIndex, int index);
void editCategoryItemAddTopping(int categoryIndex, int index);
void editCategoryItemDelTopping(int categoryIndex, int index);
void editCategoryItemPrice(int categoryIndex, int index);
void editCategoryItemDel(int categoryIndex, int index);

int main() {
  startUp();
  int option;
  do {
    {
      vector<OrderItem> order;
      printMainMenu();
      option = inputValidation(1, 3);

      switch (option) {
      case 1:
        for (size_t i = 0; i < categories.size(); i++) {
          Selection(order, i);
        }
        modifyOrderMenu(order);
        if (!order.empty())
          saveOrder(order);
        break;
      case 2:
        login();
        updateCategories();
        break;
      case 3:
        cout << "Goodbye, Thank you for using the program.\n";
        break;
      }
    }
  } while (option != 3);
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

void updateCategory(const string &filename, const int index) {
  ofstream write;
  write.open(filename);
  for (MenuItem item : categories[index].items) {
    write << item.name << ',' << item.price << endl;
    if (!item.toppings.empty()) {
      for (Topping t : item.toppings) {
        write << '+' << t.name << ',' << t.price << endl;
      }
    }
  }
  write.close();
}

void updateCategories() {
  for (int i = 0; i < categories.size(); i++) {
    updateCategory(categories[i].filename, i);
  }
}

void printMainMenu() {
  cout << "\n\n==== MAIN MENU ====\n";
  cout << "1. Customer.\n";
  cout << "2. Admin\n";
  cout << "3. Exit\n";
  cout << "Enter option: ";
}

void printCategoryInfo(int i) {
  int counter = 1;
  for (MenuItem it : categories[i].items) {
    cout << fixed << showpoint << setprecision(2);
    cout << counter << ". Name: " << it.name << " | ";
    cout << "Price: " << it.price << " " << endl;
    counter++;
  }
}

void printToppings(const vector<Topping> &toppings) {
  int counter = 1;
  cout << "\n\n==== CURRENT TOPPINGS ====\n";
  for (Topping t : toppings) {
    cout << counter << ". Topping name: " << t.name;
    cout << " | Topping price: " << t.price << endl;
    counter++;
  }
}

void printOrder(vector<OrderItem> &order) {
  cout << "\n== YOUR CURRENT ORDER ==\n";
  for (int i = 0; i < order.size(); i++) {
    cout << i + 1 << ". " << order[i].name;
    cout << " | Quantity: " << order[i].quantity << endl;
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

void Selection(vector<OrderItem> &order, int category) {
  int option;
  if (categories[category].items.empty()) {
    cout << "Sorry there are no available " << categories[category].name
         << " currently.\n";
    return;
  }
  do {
    cout << "\n\n====== " << categories[category].name << " MENU ======\n";
    printCategoryInfo(category);
    cout << "Please enter an option or 0 to leave: ";
    option = inputValidation(0, categories[category].items.size());
    if (option != 0) {
      int index = option - 1;
      OrderItem newItem;
      // picked is a reference to the picked item and its an alias to that
      // picked item
      const MenuItem &picked = categories[category].items[index];
      newItem.name = picked.name;
      newItem.price = picked.price;
      newItem.category = category;
      newItem.originalIndex = index;
      newItem.choosenToppings = toppingSelection(picked);
      order.push_back(newItem);
      cout << "\n\n" << newItem.name << " Added to order.";
    }
  } while (option != 0);
}

vector<Topping> toppingSelection(const MenuItem &picked) {
  vector<Topping> choosenToppings;
  if (picked.toppings.empty()) {
    cout << "\n\nNo available addition to this meal.\n\n";
    return choosenToppings;
  }

  int toppingCounter = 1;
  int option;
  do {
    int counter = 1;
    cout << "\n\n ==== Topping Menu ====\n";
    cout << "This is " << toppingCounter << " Topping.\n";
    for (const Topping t : picked.toppings) {
      cout << counter << ". Topping name: " << t.name << " | ";
      cout << "Topping price: " << t.price << endl;
      counter++;
    }
    cout << "Please enter an addition or 0 to leave: ";

    option = inputValidation(0, picked.toppings.size());
    if (option != 0) {
      int index = option - 1;
      choosenToppings.push_back(picked.toppings[index]);
      toppingCounter++;
    }
  } while (option != 0);
  return choosenToppings;
}

void modifyOrderMenu(vector<OrderItem> &order) {
  if (order.empty()) {
    cout << "\n\nUnable to modify because order is empty.\n";
    return;
  }
  int option;
  do {
    cout << "\n== ORDER OPTIONS==\n";
    cout << "1. Modify your Order\n";
    cout << "2. Complete your Order\n";
    cout << "Enter your choice: ";
    option = inputValidation(1, 2);
    if (option != 2) {
      if (!order.empty()) {
        int choice;
        printOrder(order);
        cout << "Please enter a item to edit or 0 to leave: ";
        choice = inputValidation(0, order.size());
        if (choice != 0) {
          int index = choice - 1;
          modifyItem(order, index);
        }
      } else {
        cout << "\n\nOrder empty.\n";
      }
    }
  } while (option != 2);
}

void modifyItem(vector<OrderItem> &order, int index) {
  int option;
  cout << "\n==== MODIFY ORDER OPTIONS ====\n";
  cout << "1. Change Quantity" << endl;
  cout << "2. Edit Toppings" << endl;
  cout << "3. Remove Meal" << endl;
  cout << "4. Back" << endl;
  cout << "Enter your choice: ";
  option = inputValidation(1, 4);

  switch (option) {
  case 1:
    modifyItemQuantity(order, index);
    break;
  case 2:
    modifyItemTopping(order, index);
    break;
  case 3:
    modifyDelMeal(order, index);
    return;
  case 4:
    break;
  }
}

void modifyItemQuantity(vector<OrderItem> &order, int index) {
  cout << "Please enter new quantity for " << order[index].name << ":";
  while (!(cin >> order[index].quantity) || order[index].quantity <= 0) {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Please enter a positive value: ";
  }
}

void modifyItemTopping(vector<OrderItem> &order, int index) {

  if (categories[order[index].category]
          .items[order[index].originalIndex]
          .toppings.empty()) {
    cout << "This meal doesn't have any available additions.\n";
    return;
  }
  int option;
  cout << "\n\n=== EDIT TOPPING MENU ===\n";
  cout << "1. Add topping.\n";
  cout << "2. Remove topping.\n";
  cout << "3. Exit.\n";
  cout << "Enter option: ";
  option = inputValidation(1, 3);

  switch (option) {
  case 1:
    modifyItemAddTop(order, index);
    break;
  case 2:
    modifyDelTop(order, index);
    break;
  case 3:
    break;
  }
}

void modifyItemAddTop(vector<OrderItem> &order, int index) {
  const MenuItem &picked =
      categories[order[index].category].items[order[index].originalIndex];
  if (picked.toppings.empty()) {
    cout << "\n\nNo available addition to this meal.\n\n";
    return;
  }
  int option;
  printToppings(picked.toppings);
  cout << "Please enter an option or 0 to leave: ";
  option = inputValidation(0, picked.toppings.size());
  if (option != 0) {
    int optionIndex = option - 1;
    order[index].choosenToppings.push_back(picked.toppings[optionIndex]);
  }
}

void modifyDelTop(vector<OrderItem> &order, int index) {
  if (order[index].choosenToppings.empty()) {
    cout << "\n\nNo available addition to this meal.\n\n";
    return;
  }
  int option;
  printToppings(order[index].choosenToppings);
  cout << "Please enter an option or 0 to leave: ";
  option = inputValidation(0, order[index].choosenToppings.size());
  if (option != 0) {
    int optionIndex = option - 1;
    order[index].choosenToppings.erase(order[index].choosenToppings.begin() +
                                       optionIndex);
  }
}

void modifyDelMeal(vector<OrderItem> &order, int index) {
  order.erase(order.begin() + index);
}

void saveOrder(vector<OrderItem> &order) {
  int orderNumber = getNextOrderNumber();
  float totalOrderPrice = 0;

  time_t now = time(0);
  tm *t = localtime(&now);

  char date[9];
  strftime(date, sizeof(date), "%Y%m%d", t);
  string orderID = "ORD-" + string(date) + "-" + to_string(orderNumber);

  ofstream file("orders.txt", ios::app);
  if (!file) {
    cout << "Error opening orders.txt for writing." << endl;
    return;
  }

  file << fixed << setprecision(2);
  file << "Order Number: " << orderNumber << endl;
  file << "Order ID: " << orderID << endl;
  char timeText[20];
  strftime(timeText, sizeof(timeText), "%Y-%m-%d %H:%M:%S", t);
  file << "Time: " << timeText << endl;

  file << fixed << showpoint << setprecision(2);
  for (size_t i = 0; i < order.size(); i++) {
    file << "  " << order[i].quantity << " x " << order[i].name;
    if (!order[i].choosenToppings.empty()) {
      for (size_t j = 0; j < order[i].choosenToppings.size(); j++) {
        file << " + " << order[i].choosenToppings[j].name;
      }
    }
    totalOrderPrice += orderItemPrice(order, i);
    file << " = " << orderItemPrice(order, i) << " SAR " << endl;
  }
  file << "\nTotal: " << totalOrderPrice << " SAR " << endl;
  file << "-------------------------" << endl;
  file.close();

  totalOrderPrice = 0;
  cout << "\n\n==== YOUR RECEIPT ====\n";
  cout << fixed << showpoint << setprecision(2);
  for (size_t i = 0; i < order.size(); i++) {
    cout << "  " << order[i].quantity << " x " << order[i].name;
    if (!order[i].choosenToppings.empty()) {
      for (size_t j = 0; j < order[i].choosenToppings.size(); j++) {
        cout << " + " << order[i].choosenToppings[j].name;
      }
    }
    totalOrderPrice += orderItemPrice(order, i);
    cout << " = " << orderItemPrice(order, i) << " SAR " << endl;
  }
  cout << "\nTotal: " << totalOrderPrice << " SAR " << endl;
  cout << "Order ID: " << orderID << endl;
}

int getNextOrderNumber() {
  ifstream file("orders.txt");
  string line;
  int count = 0;
  while (getline(file, line)) {
    if (line.find("Order Number:") == 0)
      count++;
  }
  return count + 1;
}

float orderItemPrice(vector<OrderItem> &order, int index) {
  float totalPrice = 0;
  totalPrice += order[index].price;
  if (!order[index].choosenToppings.empty()) {
    for (size_t j = 0; j < order[index].choosenToppings.size(); j++) {
      totalPrice += order[index].choosenToppings[j].price;
    }
  }
  return totalPrice * order[index].quantity;
}

void login() {
  string user;
  string pin;

  ifstream inFile("admin.txt");
  if (!inFile.is_open()) {
    cout << "Error couldn't open the admin.txt";
    return;
  }
  string tuser;
  string tpassword;
  inFile >> tuser >> tpassword;

  inFile.close();

  cout << "Enter username : ";
  cin >> user;
  cout << "Enter the password : ";
  cin >> pin;
  if (user != tuser || pin != tpassword) {
    cout << "Incorrect username or password! \n";

    return;
  }
  adminMenu();
}

void changeLogin() {
  string newuser;
  string olduser;
  string newpass;
  string oldpass;

  cout << "Enter your old user name : ";
  cin >> olduser;
  cout << "Enter your old password : ";
  cin >> oldpass;
  cout << "Enter your new user : ";
  cin >> newuser;
  cout << "Enter your new password : ";
  cin >> newpass;

  ifstream inFile("admin.txt");
  if (!inFile.is_open()) {
    cout << "Error couldn't open the admin.txt";
    return;
  }
  string tuser;
  string tpassword;
  inFile >> tuser >> tpassword;

  inFile.close();

  if (olduser != tuser || oldpass != tpassword) {
    cout << "Wrong old username or old password";
    return;
  }
  ofstream outFile("admin.txt");
  outFile << newuser << " " << newpass;
  outFile.close();
}

void adminMenu() {
  int option;
  do {
    cout << "\n\n==== ADMIN MENU ====\n";
    cout << "1. Edit categories.\n";
    cout << "2. Change login\n";
    cout << "3. Exit.\n";
    cout << "Enter an option: ";
    option = inputValidation(1, 3);
    switch (option) {
    case 1:
      editCategories();
      break;
    case 2:
      changeLogin();
      break;
    case 3:
      break;
    }
  } while (option != 3);
}

void editCategories() {
  int option;
  cout << "\n\nWhat category would you like to edit?\n";
  cout << "1. Mains.\n";
  cout << "2. Sides.\n";
  cout << "3. Drinks.\n";
  cout << "4. Exit.\n";
  cout << "Enter an option: ";
  option = inputValidation(1, 4);
  if (option != 4)
    editCategoryMenu(option - 1);
}

void editCategoryMenu(int CategoryIndex) {
  int option;
  cout << "\n\nWhat would you like to do?\n";
  cout << "1. Edit category.\n";
  cout << "2. Add Item.\n";
  cout << "3. Exit.\n";
  cout << "Enter an option: ";
  option = inputValidation(1, 3);
  switch (option) {
  case 1:
    editCategory(CategoryIndex);
    break;
  case 2:
    editCategoryAddItem(CategoryIndex);
    break;
  case 3:
    break;
  }
}

void editCategoryAddItem(int categoryIndex) {
  MenuItem newItem;
  cin.clear();
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  cout << "Please enter a name for the new item: ";
  getline(cin, newItem.name);
  while (newItem.name.empty() || newItem.name.find(',') != string::npos ||
         newItem.name[0] == '+') {
    cout << "Name can't be empty, contain a comma or start with +. Try again: ";
    getline(cin, newItem.name);
  }
  cout << "Please enter a price for the new item: ";
  while (!(cin >> newItem.price) || newItem.price <= 0) {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Please enter a positive value: ";
  }
  categories[categoryIndex].items.push_back(newItem);
}

void editCategory(int categoryIndex) {
  int option;
  do {
    cout << "\n\n==== Current Menu ====\n";
    printCategoryInfo(categoryIndex);
    cout << "Enter an option or 0 to leave: ";
    option = inputValidation(0, categories[categoryIndex].items.size());
    if (option != 0) {
      int index = option - 1;
      editCategoryItem(categoryIndex, index);
    }
  } while (option != 0);
}

void editCategoryItem(int categoryIndex, int index) {
  int option;
  do {
    cout << "\n\n ==== Edit Category Item ====\n";
    cout << "Current Item: " << categories[categoryIndex].items[index].name
         << endl;
    cout << "1. Edit item name.\n";
    cout << "2. Edit Toppings.\n";
    cout << "3. Edit Price.\n";
    cout << "4. Delete item.\n";
    cout << "5. Exit.\n";
    cout << "Enter an option: ";
    option = inputValidation(1, 5);
    switch (option) {
    case 1:
      editCategoryItemName(categoryIndex, index);
      break;
    case 2:
      editCategoryItemToppings(categoryIndex, index);
      break;
    case 3:
      editCategoryItemPrice(categoryIndex, index);
      break;
    case 4:
      editCategoryItemDel(categoryIndex, index);
      return;
    }
  } while (option != 5);
}

void editCategoryItemName(int categoryIndex, int index) {
  string name;
  MenuItem &picked = categories[categoryIndex].items[index];
  cin.clear();
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  cout << "Please enter a new name for this item: ";
  getline(cin, name);
  while (name.empty() || name.find(',') != string::npos || name[0] == '+') {
    cout << "Name can't be empty, contain a comma or start with +. Try again: ";
    getline(cin, name);
  }
  picked.name = name;
}

void editCategoryItemToppings(int categoryIndex, int index) {
  int option;
  do {
    cout << "\n\n ==== Edit Toppings Menu ====\n";
    cout << "1. Add topping.\n";
    cout << "2. Remove topping.\n";
    cout << "3. Exit.\n";
    cout << "Enter an option: ";
    option = inputValidation(1, 3);

    switch (option) {
    case 1:
      editCategoryItemAddTopping(categoryIndex, index);
      break;

    case 2:
      editCategoryItemDelTopping(categoryIndex, index);
      break;
    case 3:
      break;
    }
  } while (option != 3);
}

void editCategoryItemAddTopping(int categoryIndex, int index) {
  Topping newTop;
  MenuItem &picked = categories[categoryIndex].items[index];
  cin.clear();
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  cout << "Please enter a name for the new topping: ";
  getline(cin, newTop.name);
  while (newTop.name.empty() || newTop.name.find(',') != string::npos ||
         newTop.name[0] == '+') {
    cout << "Name can't be empty, contain a comma or start with +. Try again: ";
    getline(cin, newTop.name);
  }
  cout << "Please enter a price for the new topping: ";
  while (!(cin >> newTop.price) || newTop.price <= 0) {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Please enter a positive value: ";
  }
  picked.toppings.push_back(newTop);
}

void editCategoryItemDelTopping(int categoryIndex, int index) {
  MenuItem &picked = categories[categoryIndex].items[index];

  if (picked.toppings.empty()) {
    cout << "\n\nNo available additions for this meal.\n\n";
    return;
  }
  printToppings(picked.toppings);
  cout << "Please enter a topping number to delete or 0 to cancel: ";
  int option = inputValidation(0, picked.toppings.size());
  if (option != 0) {
    int toppingIndex = option - 1;
    string deletedName = picked.toppings[toppingIndex].name;
    picked.toppings.erase(picked.toppings.begin() + toppingIndex);
    cout << "\"" << deletedName << "\" removed from toppings.\n";
  }
}
void editCategoryItemPrice(int categoryIndex, int index) {
  MenuItem &picked = categories[categoryIndex].items[index];
  float newPrice;
  cout << "\nCurrent price for \"" << picked.name << "\": " << fixed
       << showpoint << setprecision(2) << picked.price << " SAR\n";
  cout << "Please enter a new price: ";

  while (!(cin >> newPrice) || newPrice <= 0) {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Please enter a positive value: ";
  }
  picked.price = newPrice;
  cout << "Price updated successfully.\n";
}
void editCategoryItemDel(int categoryIndex, int index) {
  vector<MenuItem> &item = categories[categoryIndex].items;
  if (index < 0 || index >= static_cast<int>(item.size())) {
    cout << "Invalid item index.\n";
    return;
  }
  string deletedName = item[index].name;
  item.erase(item.begin() + index);
  cout << "\"" << deletedName << "\" deleted from category.\n";
}
