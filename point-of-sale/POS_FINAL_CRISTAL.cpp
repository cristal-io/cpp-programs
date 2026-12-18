//****************************
//Program:  POINT OF SALE
//Author:  Marcos Cristal
// Version 1.0
//Date:  May 2022
//****************************

#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
void placeorder();
void customerMenu();
void adminMenu();
int main();


//CUSTOMER MENU
void customerMenu()
{
	ifstream dataIn;
	string description;
	float price;
	int productno, quantity;
	char choice;

	dataIn.open("product.txt");

	cout << fixed << showpoint << setprecision(2);

	//  Menu Area (static - pull data from "Product.txt")
	cout << "==================== Menu =========================" << endl;
	cout << "Product #  | Available | $ Price  | Description   |" << endl;

	while (dataIn >> productno >> quantity >> description >> price) {

		cout << productno;
		cout << "             " << quantity;
		cout << "       " << setw(5) << price;
		cout << "       " << description << endl;
	}
	cout << "===================================================\n" << endl;

	cout << "Would you like to place an order? ";
	cin >> choice;

	// User chooses to place an order or not.

	
	if (choice == 'Y')
	{
		cout << "Going to ordering menu...\n";
		placeorder();
	}
	else
	{
		if (choice == 'N')
		{
			cout << "Back to main menu..." << endl;
			cout << "\n\n\n\n\n\n\n";
			cout << "\n\n\n\n\n\n\n";
			cout << "\n\n\n\n\n\n\n";
			cout << "\n\n\n\n\n\n\n";
			main();
		}
	}

}

void placeorder()
{
	ifstream dataIn;
	ofstream dataOut;
	float price, totalcost;
	int productno, quantity;
	char orderComp;
	float const p1 = 1.00, p2 = 2.50, p3 = 5.00, p4 = 2.50; 
	float st1 = 0, st2 = 0, st3 = 0, st4 = 0;
	int q1 = 0, q2 = 0, q3 = 0, q4 = 0;

	dataIn.open("product.txt");
	dataOut.open("invoice.txt");

	cout << "\n";
	cout << "Please choose an item number:  ";
	cin >> productno;

	switch (productno)
	{
	case 101:
		cout << "How many enchiladas: ";
		cin >> q1;
		st1 = p1 * q1; // enchiladas (p1) $1.00/Ea
		cout << "Running total... " << st1 << endl;
		cout << "You have ordered " << q1 << " item(s) of product " << productno << " (enchilada) @ $1.00 each." << endl;
	case 102:
		cout << "How many tacos: ";
		cin >> q2;
		st2 = p2 * q2; // tacos (p2) $2.50/Ea
		cout << "Running total... " << st2 << endl;
		cout << "You have ordered " << q2 << " item(s) of product " << productno << " (taco) @ $2.50 each." << endl;
	case 103:
		cout << "How many burritos: ";
		cin >> q3;
		st3 = p3 * q3; // burritos (p3) $5.00/Ea
		cout << "Running total... " << st3 << endl;
		cout << "You have ordered " << q3 << " item(s) of product " << productno << " (burrito) @ $5.00 each." << endl;
	case 104:
		cout << "How many tamales: ";
		cin >> q4;
		st4 = p4 * q4; // tamale (p4) $2.50/Ea
		cout << "Running total... " << st4 << endl;
		cout << "You have ordered " << q4 << " item(s) of product " << productno << " (tamale) @ $2.50 each." << endl;
		default:
			cout << "Does this complete your order (y/n)? ";
			cin >> orderComp;


	}

	if (orderComp == 'Y')
	{
		// Invoice to Console
		totalcost = st1 + st2 + st3 + st4;

		cout << "\n\n\n" << endl;
		cout << "*** Cristal POS ***" << endl;
		cout << "****  INVOICE ****" << endl;
		cout << fixed << showpoint << setprecision(2);
		cout << "Enchiladas....." << "quantity... " << q1 << " subtotal... " << st1 << endl;
		cout << "Taco..........." << "quantity... " << q2 << " subtotal... " << st2 << endl;
		cout << "Burrito........" << "quantity... " << q3 << " subtotal... " << st3 << endl;
		cout << "Tamale........." << "quantity... " << q4 << " subtotal... " << st4 << endl;
		cout << "******************" << endl;
		cout << "Total Bill....." << totalcost << endl;
		cout << "******************" << endl;

		/// Invoice to Document

		dataOut << "*** Cristal POS ***" << endl;
		dataOut << "****  INVOICE ****" << endl;
		dataOut << fixed << showpoint << setprecision(2);
		dataOut << "Enchiladas....." << "quantity... " << q1 << " subtotal... " << st1 << endl;
		dataOut << "Taco..........." << "quantity... " << q2 << " subtotal... " << st2 << endl;
		dataOut << "Burrito........" << "quantity... " << q3 << " subtotal... " << st3 << endl;
		dataOut << "Tamale........." << "quantity... " << q4 << " subtotal... " << st4 << endl;
		dataOut << "******************" << endl;
		dataOut << "Total Bill....." << totalcost << endl;
		dataOut << "******************" << endl;
	}
	else if (orderComp == 'N')
		{
	
	// Back to primary order screen
		placeorder();
		}
}



//ADMINISTRATOR MENU
void adminMenu()
{
	ifstream dataIn;
	ofstream dataOut;
	string description;
	float price;
	int productno, quantity, p1, p2, p3, p4, p5, q1, q2, q3, q4;

	dataIn.open("product.txt");
	dataOut.open("invoice.txt");

	cout << fixed << showpoint << setprecision(2);

	//  Menu Area (static - pull data from "Product.txt")
	cout << "===============Current Menu =========================" << endl;
	cout << "Product #  | Available | $ Price  | Description   |" << endl;

	while (dataIn >> productno >> quantity >> description >> price) {

		cout << productno;
		cout << "             " << quantity;
		cout << "       " << setw(5) << price;
		cout << "       " << description << endl;
	}
	cout << "===================================================\n" << endl;
}

int main()
{

	int primMenu;
	const int CUSTOMER = 1, ADMINISTRATOR = 2, EXIT = 3;


//Primary Menu
		cout << "\n\n\n";
		cout << "=============================\n"
			 << "Cristal Point of Sale System\n"
			<< "=============================\n"
			<< "1: Customer\n"
			<< "2: Admininistrator\n"
			<< "3: Exit\n"
		    << "=============================\n"
			<< "Choose Option 1 - 3 Above:  ";
		cin >> primMenu;
		cout << "\n";

		switch (primMenu)
		{
		case CUSTOMER:
			cout << "Opening customer menu...\n\n" << endl;
			break;
		case ADMINISTRATOR:
			cout << "Opening admin menu...\n\n" << endl;
			break;
		case EXIT:
			cout << "Exiting...\n\n" << endl;
			break;
		default:
			cout << "The valid choices are 1, 2, or 3.\n\n" << endl;
		}
	
		if (primMenu == CUSTOMER)
		{
			customerMenu();
		}
		else
		{
			if (primMenu == ADMINISTRATOR)
			{
				adminMenu();
			}
		}

		return 0;
}