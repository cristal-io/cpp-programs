// ROTH_IRA_CALC.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

//*******************************************
//*Program:  ROTH IRA CALCULATOR for 2023   *
//* AUTHOR:  MARCOS CRISTAL                 *
//*   DATE:  January 18, 2023               *
//*******************************************


#include <iostream>
#include <iostream>
#include <iomanip>
#include <fstream>

using namespace std;


void single();
void joint();
void seperate();

int filingStatus;
const int SINGLE = 1, JOINT = 2, SEPERATE = 3;

int main()
{

	cout << "\n" << endl;
	cout << " ******************************************" << endl;
	cout << " * Program:  ROTH IRA CALCULATOR for 2023 *" << endl;
	cout << " * Author:  Marcos Cristal                *" << endl;
	cout << " * Date:  AUGUST 2022                     *" << endl;
	cout << " *         Version 1.0                    *" << endl;
	cout << " ******************************************" << endl;
	cout << "\n\n\n" << endl;
	cout << "How will you be filing:  " << endl;
	cout << "1 - Single" << endl;
	cout << "2 - Married, Filing Jointly" << endl;
	cout << "3 - Married, Filing Seperate" << endl;
	cout << "Enter Choice (1 - 3):  ";
	cin >> filingStatus;

	switch (filingStatus)
	{

	case SINGLE:
	break;
	case JOINT:
	break;
	case SEPERATE:
	default:
		cout << "\n" << endl;
		cout << "Choose only 1, 2, or 3" << endl;


	}

	if (filingStatus == 1)
	{
		void single();
	}
	else if (filingStatus == 2)
	{
		void joint();
	}
	
	else if (filingStatus == 3)
	{
		void seperate();

	}

	return 0;
}
void  single()
{
	cout << "single";
}

void joint()
{
	cout << "joint";
}

void seperate()
{
	cout << "seperate";
}