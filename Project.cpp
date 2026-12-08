#include <iostream>
#include <iomanip>
#include <fstream>
#include <cctype> // just for tolower() func, whole library just for one func crazy
#include <vector>
#include <limits> // to ignore a cin for numeric limits basically means to infinite and beyond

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
    float price;
    int quantity;
    Topping topping;
    DishCategories category = Main;

};

// truns enum into an actual string to be printed 
string getCategoryName(DishCategories category);
// gets the dishs and toppings for the txt file into vectors
void startUp(vector<Dish> &menu, vector<Topping> &topping);
// is the food selection function prints food list and lets user choose foods to put in their order vector
void foodSelection(const vector<Dish> &menu, vector<Dish> &order, vector<Topping> &topping);
// to be made
void toppingChoices(int orderCounter, vector<Topping> &topping, vector<Dish> &order);
//modifyorder
void modifyOrder(vector<Dish>& order, vector<Topping>& topping);

int main()
{
 cout << "==== WELCOME TO THE BEST RESTURANT ====" << endl;
 vector<Dish> menu; //all dishes
 vector<Dish> order; // the current order
 vector<Topping> topping; // all toppings
 startUp(menu, topping);
 foodSelection(menu, order, topping); 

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

void startUp(vector<Dish> &menu, vector<Topping> &topping)
{
  string name;
  float price = 0.0;
  int category;
  Dish newDish;
  Topping newTopping;

  ifstream read("dish.txt");
  if(!read.is_open())
  {
    cout << "==========ERROR OPENING DISH FILE==========";
    exit(-1);
  }
  while(read >> name >> price >> category) 
  {
  
    newDish.name = name;
    newDish.price = price;

    if (category == 0)
      newDish.category = Main;
    else if (category == 1)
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
  while(read >> name >> price)
  {

    newTopping.name = name;
    newTopping.price = price;

    topping.push_back(newTopping); 
  }

  read.close();

  if(topping.empty())
  {
    cout << "TOPPINGS FILE IS EMPTY";
    exit(-1);
  }
}

void foodSelection(const vector<Dish> &menu, vector<Dish> &order, vector<Topping> &topping)
{
  int choice;
  int counter;
  int orderCounter = 0;
  float orderPrice = 0;
  do
  {

    cout << "========== Meal Menu ==========\n";
    counter = 1;
    for (int i = 0; i < menu.size(); i++)
    {
      cout << fixed << showpoint << setprecision(2);
      cout << counter << ". " << "Name: " << menu[i].name;
      cout << " | Price: " << menu[i].price << " SAR";
      cout << " | Category: " << getCategoryName(menu[i].category) << endl;
      counter++;
    }
    cout << "Enter a dish number, or 0 to finish: ";
    while(!(cin >> choice) || choice > counter - 1 || choice < 0)
    {
      cout << "Invalid input. Please enter a choice from 0 to " << counter - 1 << " : ";
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    if (choice >= 1 && choice <= menu.size())
    {

      order.push_back(menu[choice-1]);
      char confirm = 'n';
      if (order[orderCounter].category == Main)
      {

        cout << "would you like to add some toppings(y/n): ";
        while(!(cin >> confirm) || 
        (tolower(confirm) != 'y' && tolower(confirm) != 'n'))
        {
          cin.clear();
          cin.ignore(numeric_limits<streamsize>::max(), '\n');
          cout << "Pleaser enter y or n: ";
        }
      }
      if(confirm == 'y')
        toppingChoices(orderCounter, topping, order);

      int quantity = 0;
      cout << "Please enter a quantity for this specific meal: ";

      while(!(cin >> quantity) || quantity <= 0 )
      {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a quantity that is greater than 0: ";
      }

      order[orderCounter].quantity = quantity;

      cout << '\n' << menu[choice-1].name << " added to order." << endl;

      orderCounter++;
    }

  }while(choice != 0);

  if (!order.empty())
  {
    char modify;
    do 
    { 
  	  cout << "\n== OREDER OPYIONS==\n";
  	  cout << "1. Modify your Order\n";
  	  cout << "2. Complete your Oreder\n";
  	  cout << "Enter your choice: ";
  	  cin >> modify;
  	  modify = tolower(modify);
  	  if(modify == '1')
  	  {
  		  modifyOrder(order, topping);
	    }
	    else if(modify != '2')
	      cout << "Invalid choice. enter 1 or 2.\n";
      
    }while(modify != '2');

    cout << endl;
    cout << "=== This is your order ===" << endl;

    counter = 1;
    for (int i = 0; i < order.size(); i++)
    {
      cout << fixed << showpoint << setprecision(2);
      cout << counter << ". " << "Name: " << order[i].name;
      if(order[i].category == 0)
         cout << " | Additon: " << (order[i].topping.name != "" ? order[i].topping.name: "No topping");
      cout << " | Dish price: " << order[i].price << " SAR";
      if (order[i].category == 0)
        cout << " | Additon price: " << order[i].topping.price << " SAR";
      cout << " | Total dish price: " << order[i].price + order[i].topping.price << " SAR";
      cout << " | Quantity: " << order[i].quantity << endl;
  
 
      orderPrice += (order[i].price + order[i].topping.price) * order[i].quantity;
      counter++;
    }
    
    cout << "Total order price: " << orderPrice << " SAR" << endl;
  }
  else
    cout << "\nyou haven't ordered anything." << endl;
}

void toppingChoices(int orderCounter, vector<Topping> &topping, vector<Dish> &order)
{
  int choice; 
  int counter = 1;

  cout << "\n====== Toppings ======\n";
  for (int i = 0; i < topping.size(); i++)
  {
    cout << fixed << showpoint << setprecision(2);
    cout << counter << ". Name: " << topping[i].name;
    cout << " | Price: " << topping[i].price << endl;
    counter++;
  }

  cout << "Enter choice: ";

  while(!(cin >> choice) || choice > counter - 1 || choice <= 0)
  {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Please enter a choice from 1 to " << counter - 1 << " : ";
  }

  if (choice >= 1 && choice <= topping.size())
  {
    order[orderCounter].topping.name = topping[choice-1].name;
    order[orderCounter].topping.price = topping[choice-1].price;
  }
  
}
void modifyOrder(vector<Dish>& order,vector<Topping>& topping)
{

	int choice;
	int option;

	cout << "\n== YOUR CURRENT ORDER ==\n";
	for(int i = 0 ; i < order.size() ;i++)
	{
		cout << i+1 << ". " << order[i].name;
    if (order[i].category == Main)
      cout << " | Additon: " << order[i].topping.name;
    cout << " | Quantity: " << order[i].quantity << endl;
	}

	cout << "Enter meal number to modify: ";
	while(!(cin>>choice) || choice < 1 || choice>order.size())
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout <<"Invalid choice. Please enter a choic between 1 to " << order.size() << " : " << endl;
	}

	cout << "\n==== MODIFY ORDER OPTIONS ====\n";
	cout << "1. Change Quantity" << endl;
	cout << "2. Change Topping" << endl;
	cout << "3. Remove Meal" << endl;
  cout << "4. Back" << endl;
	cout << "Enter your choice: ";
	
	while(!(cin >> option) || option < 1 || option > 4)
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "enter 1, 2 or 3: ";
	}

	switch(option)
	{
    case 1:
		  cout << "enter new quantity: ";
		  while(!(cin>>order[choice-1].quantity) || order[choice-1].quantity <=0)
		  {
			  cin.clear();
			  cin.ignore(numeric_limits<streamsize>::max(), '\n');
			  cout << "enter a quantity greater than 0: ";
		  }
		  cout << " Quantity updated successfully.\n";
      break;

	  case 2:
		  if(order[choice-1].category == Main)
		  {
		    toppingChoices(choice-1 , topping, order);
        cout << "Topping updated successfully.\n";
	    }
	    else
	    {
		    cout << "Topping are not available for this meal.\n";
	    }
      break;
  
    case 3:
	    order.erase(order.begin() + choice-1);
	    cout << "Meal removed successfully.\n";
      break;
    
    case 4:
      cout << "Goodbye!";
      break;

  }
}
