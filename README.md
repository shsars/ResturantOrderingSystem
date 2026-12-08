# ResturantOrderingSystem

Code Documentation

This project inculdes these libraries:
iostream - used to output text and input data.
iomanip - used to format outputed values mostly for prices.
fstream - used to input and output data onto files.
cctype - just for tolower() for a conformation option.
vector - used instead of arrays due to their versitality and easier use.
limits - used to get a max value for cin.ignore()

first ill discuss the 2 structures we have:
Dish - this structures is a template for dish we are going to input into the system or use to add to orders. We use this because it allows us to create many different dish quickly and easily. We also store them into a vector called menu(menu holds all dish the user can choose from).

topping - this is just to make toppings the same way the dish is usetopping - this is jus to make toppings the same way the dish is used.

now for catogery we use something called an enum which stands for enumerations and they are basically a way for representing intger data as a words so instead of writing 0 for a main meal in the code we can just use Main. also we use this in the txt file of dish.txt because its alot more diffcult to read 2 multiple strings from a file and seperate them accordingly.

MOST IMPORTANT DATA:
1.Vector<Dish> menu - holds all possible dishes from the txt file.
2.Vector<Topping> topping - holds all possible toppings from the txt file.
3.Vector<Dish> Order - holds all selected dishes.

now we have 5 functions in this program:
1. string getCategoryName - this gets the category name and turns it from a enum int into a string we use it to display the name of the category instead of the int.
2. void startUp - this is a function that runs at the beginning of the program what it basically does is read from the files dish.txt and topping.txt and inputs all of the data into the memory. It puts them into 2 vectors menu and topping. Also this function will stop the program if one of the files is empty or non existent.
3. foodSelection - this function lets the user select from all of the dishes in memory and asks them which he would like to add to the order vector, now based on the dish if its a side or main it will allow the user to pick a topping if they would like to. This vector always asks the user to specify the quantity of the dish.
4. toppingChoice - lets the user specify which topping they would like on their dish.
5. modifyOrder - The Modify Order function allows customers to edit their current orders. Customers can change the meal quantity, update toppings, remove meals, or go back to the previous menu. The program updates the order and displays a confirmation message after each modification. 

