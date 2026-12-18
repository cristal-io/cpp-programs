/******************************************************************************

Program:  Tax payment calculator
Author:  Marcos Cristal
Date:  April 17, 2022

*******************************************************************************/

#include <iostream>
#include <iomanip>
using namespace std;

int
main()
{

    float taxRate, t1, t2, t3, t4, t5, t6, t7, t8;
    int income, taxPayment, ps1, ps2, ps3, ps4, ps5, ps6, ps7;

    // tax tiers
    t1 = .1575;
    t2 = .2075;
    t3 = .2575;
    t4 = .3075;
    t5 = .3575;
    t6 = .4075;
    t7 = .4575;
    t8 = .5075;

    cout << "**************************************" << endl;
    cout << "*                                    *" << endl;
    cout << "*        Progressive Tax Rate        *" << endl;
    cout << "*                                    *" << endl;
    cout << "*     INCOME              RATE       *" << endl;
    cout << "*     $0 - 20,000 =       15.750%    *" << endl;
    cout << "*     20,001 - 45,000 =   20.750%    *" << endl;
    cout << "*     45,001 - 75,000 =   25.750%    *" << endl;
    cout << "*     75,001 - 100,000 =  30.750%    *" << endl;
    cout << "*     100,001 - 125,000 = 35.750%    *" << endl;
    cout << "*     125,001 - 145,000 = 40.750%    *" << endl;
    cout << "*     145,001 - 170,000 = 45.750%    *" << endl;
    cout << "*     170,001 and above = 50.750%    *" << endl;
    cout << "*                                    *" << endl;
    cout << "**************************************" << endl;
    cout << "\n" << endl;
    cout << "Enter your annual income? " << endl;
    cin >> income;
    cout <<
        "Based on your income, your progressive tax payment are as follows:  " <<
        endl;

    if (income >= 0 && income <= 20000)
    {
        ps1 = t1 * income;

        cout << "Your taxable income on the amount between $0 - $20,000 is " << ps1
            << endl;
    }

    return 0;
}


