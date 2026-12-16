#include <iostream>
#include <iomanip>
#include <fstream>
#include <cctype> // just for tolower() func, whole library just for one func crazy
#include <vector>
#include <limits> // to ignore a cin for numeric limits basically means to infinite and beyond
#include <ctime>  // to get the exact time of the order
#include <string> // to use string class
#include <sstream>
using namespace std;

enum DishCategories
{
  Main = 0,
  Side = 1
};

struct Topping
{
  string name;
  float price = 0.0;
};
struct Dish
{
  string name;
  float price = 0.0;
  int quantity;
  Topping topping;
  DishCategories category = Main;
};

// vectors as global variables cuz every func uses em so I dont want to pass them by refrence each time
vector<Dish> menu;       // all dishes
vector<Dish> order;
vector<Topping> topping; 

string getCategdryName(DishCategories category);

void startUp();

void mainMenu();
void login();

void printMenu();
void printTopping();

void foodSelection();

void toppingChoices(Dish &dish);

void modifyOrder();

void saveOrder(float total);
int getNextOrderNumber();

void editTxtFiles();
//all functions under it are called by it
void editDishMenu();
void editDish();
void addDish();
void delDish();
// all functions under it are called by it
void editToppingMenu();
void editTopping();
void addTopping();
void delTopping();

void fooddescription();

void updateTxtFiles();

int main()
{
  cout << "==== WELCOME TO THE BEST RESTURANT ====" << endl;
  startUp();
  mainMenu();
  /*editTxtFiles();
  while (menu.empty() || topping.empty())
  {
    cout << "\n=====WARNING=====\n";
    cout << (menu.empty() ? "Menu is empty" : "Menu is fine" ) << endl;
    cout << (topping.empty() ? "Toppings is empty" : "Toppings is fine" ) << endl;
    cout << "=====WARNING=====\n";
    updateTxtFiles();
    editTxtFiles();
  }
  updateTxtFiles()
  fooddescription();
  foodSelection();
  modifyOrder();
  cout << "== Thank you for trying our restaurant ==\n";*/
  return 0;
}

string getCategoryName(DishCategories category)
{
  switch (category)
  {
    case Main:
      return "Main";

    case Side:
      return "Side";

    default:
      return "Unknown";
  }
}

void startUp()
{
  ifstream read("dish.txt");
  if (!read.is_open())
  {
    cout << "==========ERROR OPENING DISH FILE==========";
    exit(-1);
  }
  string line;
  while (getline(read, line))
  {
    if (line.empty()) continue;
    stringstream ss(line);
    string name;
    string priceTxt;
    string categoryTxt;

    getline(ss, name, ',');
    getline(ss, priceTxt, ',');
    getline(ss, categoryTxt, ',');

    Dish newDish;
    newDish.name = name;
    newDish.price = stof(priceTxt);
    int category = stoi(categoryTxt);

    if (category == Main)
      newDish.category = Main;
    else if (category == Side)
      newDish.category = Side;
    else
    {
      cout << "INVALID CATEGORY FOR ONE OF THE DISHES";
      read.close();
      exit(-1);
    }
    menu.push_back(newDish);
  }

  read.close();

  read.open("topping.txt");
  if (!read.is_open())
  {
    cout << "========== ERROR OPENING TOPPINGS FILE ==========";
    exit(-1);
  }
  while (getline(read, line))
  {
    if (line.empty()) continue;

    stringstream ss(line);
    string name;
    string priceTxt;

    getline(ss, name, ',');
    getline(ss, priceTxt, ',');

    
    Topping newTopping;
    newTopping.name = name;
    newTopping.price = stof(priceTxt);

    topping.push_back(newTopping);
  }

  read.close();

}

void mainMenu()
{
	int choice;
	do
	{
    cout<<"\n\n====This is a main menu====\n";
    cout<<"1.Customer\n";
    cout<<"2.Admin\n";
    cout<<"3.Exit program\n";
    cout<<"Select an option : ";
    cin>>choice;
    cin.clear();
    cin.ignore();
    switch(choice)
    {
      case 1:
      if (menu.empty() || topping.empty())
        {
          cout << "\n=====WARNING=====\n";
          cout << (menu.empty() ? "Menu is empty" : "Menu is fine" ) << endl;
          cout << (topping.empty() ? "Toppings is empty" : "Toppings is fine" ) << endl;
          cout << "=====WARNING=====\n";
          cout << "Please use a different machine, this machine hasn't been setup.\n";
          break;
        }
        foodSelection();
        modifyOrder();
        break;
      case 2:
        login();
        break;
      case 3:
        cout<<"Goodbye";
        break;	
    }
  }while(choice!=3);
}

void login()
{
  int tries = 0;
	string user;
	string pin;
	do
  {
	cout<<"Enter username : ";
	cin>>user;
	cout<<"Enter the password : ";
	cin>>pin;
  if( user == "Admin" || pin == "Password" )
  {
    break;
  }
  cout<<"Incorrect username or password! \n";
  tries++;
  }while(tries < 3);
  if (tries >= 3)
  {
    cout << "You failed 3 times, leaving admin menu.";
    return;
  }
	editTxtFiles();
	updateTxtFiles();
}

void printMenu()
{
  cout << "========== Meal Menu ==========\n";
  for (int i = 0; i < menu.size(); i++)
    {
      cout << fixed << showpoint << setprecision(2);
      cout << i + 1 << ". " << "Name: " << menu[i].name;
      cout << " | Price: " << menu[i].price << " SAR";
      cout << " | Category: " << getCategoryName(menu[i].category) << endl;
    }
}
void printTopping()
{
  cout << "\n====== Toppings ======\n";
  for (int i = 0; i < topping.size(); i++)
  {
    cout << fixed << showpoint << setprecision(2);
    cout << i + 1 << ". Name: " << topping[i].name;
    cout << " | Price: " << topping[i].price << endl;
  }
}

void foodSelection()
{
  int choice;
  do
  {
    printMenu();
    cout << "Enter a dish number, or 0 to finish: ";
    while (!(cin >> choice) || choice > menu.size() || choice < 0)
    {
      cout << "Invalid input. Please enter a choice from 0 to " << menu.size() << " : ";
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    int index = choice - 1;

    if (choice >= 1 && choice <= menu.size())
    {
      order.push_back(menu[index]);
      char confirm = 'n';
      if (order.back().category == Main)
      {

        cout << "would you like to add some toppings(y/n): ";
        while (!(cin >> confirm) ||
               (tolower(confirm) != 'y' && tolower(confirm) != 'n'))
        {
          cin.clear();
          cin.ignore(numeric_limits<streamsize>::max(), '\n');
          cout << "Please enter y or n: ";
        }
      }
      if (tolower(confirm) == 'y')
        toppingChoices(order.back());

      int quantity = 0;
      cout << "Please enter a quantity for this specific meal: ";

      while (!(cin >> quantity) || quantity <= 0)
      {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a quantity that is greater than 0: ";
      }

      order.back().quantity = quantity;

      cout << '\n'
           << menu[index].name << " added to order." << endl;

    }

  } while (choice != 0);
}

void toppingChoices(Dish &dish)
{
  int choice;

  printTopping();
  cout << "Enter choice or 0 to leave: ";

  while (!(cin >> choice) || choice > topping.size() || choice < 0)
  {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Please enter a choice from 1 to " << topping.size() << " : ";
  }
  int index = choice - 1;

  if (index >= 0 && index < topping.size())
  {
    dish.topping.name = topping[index].name;
    dish.topping.price = topping[index].price;
  }
}
void modifyOrder()
{
 float orderPrice = 0;
 char modify;
 if (!order.empty())
 {
    do
    {
      cout << "\n== ORDER OPTIONS==\n";
      cout << "1. Modify your Order\n";
      cout << "2. Complete your Order\n";
      cout << "Enter your choice: ";
      cin >> modify;
      if (modify == '1')
      {
      int choice;
      int option;

      cout << "\n== YOUR CURRENT ORDER ==\n";
      for (int i = 0; i < order.size(); i++)
      {
        cout << i + 1 << ". " << order[i].name;
        if (order[i].category == Main)
          cout << " | Topping: " << order[i].topping.name;
        cout << " | Quantity: " << order[i].quantity << endl;
      }

      cout << "Enter meal number to modify: ";
      while (!(cin >> choice) || choice < 1 || choice > order.size())
      {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice. Please enter a choice between 1 to " << order.size() << " : " << endl;
      }

      cout << "\n==== MODIFY ORDER OPTIONS ====\n";
      cout << "1. Change Quantity" << endl;
      cout << "2. Change Topping" << endl;
      cout << "3. Remove Meal" << endl;
      cout << "4. Back" << endl;
      cout << "Enter your choice: ";

      while (!(cin >> option) || option < 1 || option > 4)
      {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "enter a number between 1 and 4: ";
      }
      int index = choice - 1;

      switch (option)
      {
        case 1:
          cout << "enter new quantity: ";
          while (!(cin >> order[index].quantity) || order[index].quantity <= 0)
          {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "enter a quantity greater than 0: ";
          }
          cout << " Quantity updated successfully.\n";
          break;

        case 2:
          if (order[index].category == Main)
          {
            toppingChoices(order[index]);
            cout << "Topping updated successfully.\n";
          }
          else
          {
            cout << "Toppings are not available for this meal.\n";
          }
          break;

        case 3:
          order.erase(order.begin() + index);
          cout << "Meal removed successfully.\n";
          if (order.empty())
          {
            cout << "Your order is now empty. Exiting the program.\n";
            return;
          }
          break;

        case 4:
          cout << "Goodbye!";
          break;
    	}
     }
    } while (modify != '2');
    cout << "=== This is your order ===" << endl;

    if (!order.empty())
    {
      for (int i = 0; i < order.size(); i++)
      {
        cout << fixed << showpoint << setprecision(2);
        cout << i + 1 << ". " << "Name: " << order[i].name;
        if (order[i].category == Main)
          cout << " | Topping: " << (order[i].topping.name != "" ? order[i].topping.name : "No topping");
        cout << " | Dish price: " << order[i].price << " SAR";
        if (order[i].category == Main)
          cout << " | Additon price: " << order[i].topping.price << " SAR";
        cout << " | Total dish price: " << order[i].price + order[i].topping.price << " SAR";
        cout << " | Quantity: " << order[i].quantity << endl;

        orderPrice += (order[i].price + order[i].topping.price) * order[i].quantity;
      }

      
      cout << "Total order price: " << orderPrice << " SAR" << endl;
      saveOrder(orderPrice);
    }
    else
      cout << "\nyou haven't ordered anything." << endl;
  }
}

// getting next order's number.
int getNextOrderNumber()
{
  ifstream file("orders.txt");
  string line;
  int count = 0;
  while (getline(file, line))
  {
    if (line.find("Order Number:") == 0)
      count++;
  }
  return count + 1;
}

void saveOrder(float total)
{
  int orderNumber = getNextOrderNumber();

  time_t now = time(0);
  tm *t = localtime(&now);

  char date[9];
  strftime(date, sizeof(date), "%Y%m%d", t);
  string orderID = "ORD-" + string(date) + "-" + to_string(orderNumber);

  ofstream file("orders.txt", ios::app);
  if (!file)
  {
    cout << "Error opening orders.txt for writing." << endl;
    return;
  }

  file << fixed << setprecision(2);
  file << "Order Number: " << orderNumber << endl;
  file << "Order ID: " << orderID << endl;
  char timeText[20];
  strftime(timeText, sizeof(timeText), "%Y-%m-%d %H:%M:%S", t);
  file << "Time: " << timeText << endl;

  for (size_t i = 0; i < order.size(); i++)
  {
    file << "  " << order[i].quantity << " x " << order[i].name;
    if (!order[i].topping.name.empty())
      file << " + " << order[i].topping.name;
    file << " = " << (order[i].price + order[i].topping.price) * order[i].quantity << " SAR " << endl;
  }
  file << "Total: " << total << " SAR " << endl;
  file << "-------------------------" << endl;

  cout << "Order ID: " << orderID << endl;
}

void editTxtFiles()
{
  int choice;

  do {
    cout << "\n\n============ADMIN MENU============\n";
    cout << "What would you like to add, change or remove?\n";
    cout << "1. Dishes\n";
    cout << "2. Toppings\n";
    cout << "3. Exit\n";
    cout << "Enter choice: ";
    while (!(cin >> choice) || choice < 1 || choice > 3)
    {
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << "enter 1, 2 or 3: ";
    }
    switch (choice)
    {
    case 1:
      editDishMenu();
      break;
    case 2:
      editToppingMenu();
      break;
    case 3:
      break;
    }
  }while(choice != 3);
}

void editDishMenu()
{
  int choice;

  do {
    cout << "\n\n== Dish Edit Menu ==\n";
    cout << "1. Edit a dish\n";
    cout << "2. Add a dish\n";
    cout << "3. Delete a dish\n";
    cout << "4. exit\n";
    cout << "Enter choice: ";
    while (!(cin >> choice) || choice < 1 || choice > 4)
      {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "enter a choice from 1 to 4 : ";
      }
      
    switch(choice)
    {
      case 1:
        editDish();
        break;
      case 2:
        addDish();
        break;
      case 3:
        delDish();
        break;
      case 4:
        break;
    }
  }while(choice != 4);
}

void editDish()
{
 if (menu.empty())
 {
   cout << "\n\nMenu is empty.";
   return;
 }
 int option;
 printMenu();
 cout << "Which dish would you like to modify?\n";
 cout << "Enter dish number or 0 to leave: ";
 while (!(cin >> option) || option < 0 || option > menu.size())
 {
   cin.clear();
   cin.ignore(numeric_limits<streamsize>::max(), '\n');
   cout << "enter a choice from 0 to " << menu.size() <<  " : ";
 }
 if (option != 0)
 {
  int index = option - 1;
  int choice;
  do
  {
    cout << "\n\n=== Dish modification ===\n";
    cout << "|Editing " << menu[index].name << "|" << '\n';
    cout << "1. Edit name\n";
    cout << "2. Edit price\n";
    cout << "3. Edit category\n";
    cout << "4. exit\n";
    cout << "Enter choice: ";
    
    while (!(cin >> choice) || choice < 1 || choice > 4 )
    {
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << "enter a choice from 1 to 4 : ";
    }

    switch(choice)
    {
      case 1:
        {
        string newName;
        cout << "Please enter a new name for the dish: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, newName);
        menu[index].name = newName;
        }
        break;
      case 2:
        {
        double newPrice;
        cout << "Please enter a new price for the dish: ";
        cin >> newPrice;
        menu[index].price = newPrice;
        }
        break;
      case 3:
        {
          string newCategory;
          do{
            cout << "Enter a new category for the dish(main or side)";
            cin >> newCategory;
            for (char& c : newCategory)
              {
                c = tolower(c);
              }
          }while(newCategory != "main" && newCategory != "side");
          if (newCategory == "main")
            menu[index].category = Main;
          else 
            menu[index].category = Side;
        }
        break;
      case 4:
        break;
    }
  }while(choice != 4);
 }
}

void addDish()
{
  Dish newDish;
  cout << "Please enter the name of the dish: ";
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  getline(cin, newDish.name);
  cout << "Please enter the price of the dish: ";
  while(!(cin >> newDish.price) || newDish.price <= 0)
  {
   cin.clear();
   cin.ignore(numeric_limits<streamsize>::max(), '\n');
   cout << "Please enter a positive value: ";
  }
  string newCategory;
  do
  {
    cout << "Please enter the category of the dish(main or side): ";
    cin >> newCategory;
    for (char& c : newCategory)
      {
        c = tolower(c);
      }
  }while(newCategory != "main" && newCategory != "side");

  if (newCategory == "main")
    newDish.category = Main;
  else 
    newDish.category = Side;

  menu.push_back(newDish);
}

void delDish()
{
 if (menu.empty())
 {
   cout << "\n\nMenu is empty.";
   return;
 }
 int option;
 cout << "\n\n= CURRENT MENU OPTIONS ==\n";
 printMenu();
 cout << "Which dish would you like to delete\n";
 cout << "Enter dish number: ";
 while (!(cin >> option) || option < 1 || option > menu.size())
 {
   cin.clear();
   cin.ignore(numeric_limits<streamsize>::max(), '\n');
   cout << "enter a choice from 1 to " << menu.size() <<  " : ";
 }
 int index = option - 1;
 menu.erase(menu.begin() + index);
}

void editToppingMenu()
{
  int choice;

  do {
    cout << "\n\n== Topping Edit Menu ==\n";
    cout << "1. Edit a topping\n";
    cout << "2. Add a topping\n";
    cout << "3. Delete a topping\n";
    cout << "4. exit\n";
    cout << "Enter choice: ";
    while (!(cin >> choice) || choice < 1 || choice > 4)
      {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "enter a choice from 1 to 4 : ";
      }
      
    switch(choice)
    {
      case 1:
        editTopping();
        break;
      case 2:
        addTopping();
        break;
      case 3:
        delTopping();
        break;
      case 4:
        break;
    }
  }while(choice != 4);
}

void editTopping()
{
 if (topping.empty())
 {
   cout << "\n\nThere are no toppings, Please add some toppings!\n";
   return;
 }
 int option;
 printTopping();
 cout << "Which topping would you like to modify?\n";
 cout << "Enter topping number or 0 to leave: ";
 while (!(cin >> option) || option < 0 || option > topping.size())
 {
   cin.clear();
   cin.ignore(numeric_limits<streamsize>::max(), '\n');
   cout << "enter a choice from 0 to " << topping.size() <<  " : ";
 }

 if (option != 0)
 {
   int choice;
   int index = option - 1;
   do
   {
     cout << "\n\n=== topping modification ===\n";
     cout << "|Editing " << topping[index].name << "|" << '\n';
     cout << "1. Edit name\n";
     cout << "2. Edit price\n";
     cout << "3. exit\n";
     cout << "Enter choice: ";
     
     while (!(cin >> choice) || choice < 1 || choice > 3 )
     {
       cin.clear();
       cin.ignore(numeric_limits<streamsize>::max(), '\n');
       cout << "enter a choice from 1 to 3 : ";
     }
     switch(choice)
     {
       case 1:
         {
         string newName;
         cout << "Please enter a new name for the dish: ";
         cin.ignore(numeric_limits<streamsize>::max(), '\n');
         getline(cin, newName);
         topping[index].name = newName;
         }
         break;
       case 2:
         {
         double newPrice;
         cout << "Please enter a new price for the dish: ";
         cin >> newPrice;
         topping[index].price = newPrice;
         }
         break;
       case 3:
         break;
     }
   }while(choice != 3);
 }
}

void addTopping()
{
  Topping toppingNew;
  cout << "Please enter the name of the topping: ";
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  getline(cin, toppingNew.name);
  cout << "Please enter the price of the topping: ";
  while(!(cin >> toppingNew.price) || toppingNew.price <= 0)
  {
   cin.clear();
   cin.ignore(numeric_limits<streamsize>::max(), '\n');
   cout << "Please enter a postive value: ";
  }

  topping.push_back(toppingNew);
}

void delTopping()
{
 if (topping.empty())
 {
   cout << "\n\nThere are no toppings,lease add some toppings!\n";
   return;
 }
 int option;
 cout << "\n\n= CURRENT TOPPINGS OPTIONS ==\n";
 printTopping();
 cout << "Which topping would you like to delete\n";
 cout << "Enter topping number: ";
 while (!(cin >> option) || option < 1 || option > topping.size())
 {
   cin.clear();
   cin.ignore(numeric_limits<streamsize>::max(), '\n');
   cout << "enter a choice from 1 to " << topping.size() <<  " : ";
 }
 int index = option - 1;
 topping.erase(topping.begin() + index);
}

void updateTxtFiles()
{
  ofstream write("dish.txt", ios::trunc);
  for (Dish dish : menu)
    write << dish.name << "," << dish.price << "," << dish.category << endl;
  write.close();

  write.open("topping.txt", ios::trunc);
  for (Topping t : topping)
    write << t.name << "," << t.price << endl;
  write.close();
}

void fooddescription()
{
	cout << "====== !The dishes include --meat or chicken-- with their sauces! ======\n";
	cout << "==== This restaurant serves the customer exactly what they order ====\n";
	cout << "= I hope you have a wonderful experience. =\n";
};
