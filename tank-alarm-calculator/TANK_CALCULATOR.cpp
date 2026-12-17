//****************************
// Program:  TANK ALARM CALCULATOR
// Author:   Marcos Cristal
// Version:  3.1
// Date:     AUGUST 2022
// Rev:      April 2023
// Rev:      December 2026  (added EFR and IFR alarm calculations)
// Rev:      December 2026  (cleaned up formatting, menu loop, and input handling)
//****************************

#include <iostream>
#include <iomanip>
#include <limits>
using namespace std;


void EFR();
void IFR();
void CONE();
void feetinches(double inches);
void printlevel(double inches);
bool readDouble(double& value);
bool readInt(int& value);


// Input helpers (v3.1): if the user types something that is not a number,
// clear the error, throw away the bad text, and ask again.
// Returns false only when there is no more input (end of file).
bool readDouble(double& value)
{
	while (!(cin >> value))
	{
		if (cin.eof()) return false;
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "That is not a number.  Please try again:  " << endl;
	}
	return true;
}

bool readInt(int& value)
{
	while (!(cin >> value))
	{
		if (cin.eof()) return false;
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "That is not a number.  Please try again:  " << endl;
	}
	return true;
}


int main()
{
	int choice = 0;

	// Splash screen //
	cout << "\n" << endl;
	cout << " *********************************" << endl;
	cout << " *Program:  TANK ALARM CALCULATOR*" << endl;
	cout << " *    Author:  Marcos Cristal    *" << endl;
	cout << " *         Version 3.1           *" << endl;
	cout << " *      Date:  December 2026     *" << endl;
	cout << " *********************************" << endl;
	cout << "\n";
	cout << "             ***                 " << endl;
	cout << "\n";

	// Menu loop: after each tank calculation, return to the menu (v3.1)
	do
	{
		// Static Menu //
		cout << " =================================" << endl;
		cout << " Type    | Description           |" << endl;
		cout << " (1) EFR   External Floating Roof" << endl;
		cout << " (2) IFR   Internal Floating Roof" << endl;
		cout << " (3) CR    Cone Roof - No Floater" << endl;
		cout << " (4) EXIT                        " << endl;
		cout << " =================================\n" << endl;

		cout << " Choose tank roof type or EXIT:  ";
		if (!readInt(choice))
		{
			break;   // no more input
		}

		switch (choice)
		{
		case 1: EFR(); break;
		case 2: IFR(); break;
		case 3: CONE(); break;
		case 4: cout << "\n\nExiting TANK ALARM CALCULATOR." << endl; break;
		default: cout << "\n\nInvalid choice.  Please choose again." << endl; break;
		}
		cout << "\n";
	} while (choice != 4);

	return 0;
}


void EFR()
{
	double flowrate, shell_top, shell_bbls, seal_dim, roof_float;
	int react_min;
	double react_bbls, start_bbls, start_level;
	double safe_fill, hi_alarm, red_alarm, hi_hi_alarm, low_low_alarm;

	// EFR reaction time default is 4 minutes (Alarm Level Guidance Document)
	react_min = 4;

	cout << fixed << setprecision(3);
	cout << "\n" << endl;
	cout << "\n" << endl;
	cout << " *********************************" << endl;
	cout << " *                               * <-- Top of Shell" << endl;
	cout << " *                               * <-- HI-HI" << endl;
	cout << " *                               * <-- Redundant" << endl;
	cout << " *            EFR                * <-- HI" << endl;
	cout << " *                               * <-- SF (Safe Fill)" << endl;
	cout << " *                               *" << endl;
	cout << " *                               * <-- Low Alarm (set by Operations)" << endl;
	cout << " * |___________________________| *" << endl;
	cout << " *                               * <-- LL (Low-Low)" << endl;
	cout << " *                               * <-- Roof Flotation" << endl;
	cout << " *********************************" << endl;
	cout << "\n";
	cout << "\n";
	cout << "Levels are entered in INCHES above the datum plate, from the strapping chart." << endl;
	cout << "What is the maximum flowrate (BPH) into this tank?  " << endl;
	if (!readDouble(flowrate)) return;   // input ended
	cout << "What is the top of tank shell level (inches above the datum plate) based on the strapping chart?  " << endl;
	if (!readDouble(shell_top)) return;   // input ended
	cout << "What is the volume (Bbls) at the top of tank shell based on the strapping chart?  " << endl;
	if (!readDouble(shell_bbls)) return;   // input ended
	cout << "What is the seal dimension (inches, product level to the top of the secondary seal)?  " << endl;
	if (!readDouble(seal_dim)) return;   // input ended
	cout << "What is the initial roof flotation level (inches above the datum plate) based on the strapping chart?  " << endl;
	if (!readDouble(roof_float)) return;   // input ended

	// Volume filling while the operator reacts, then back it off the shell volume
	react_bbls = (flowrate / 60) * react_min;
	start_bbls = shell_bbls - react_bbls;
	cout << "In " << react_min << " minutes at " << flowrate << " BPH the tank takes on " << react_bbls << " bbls." << endl;
	cout << "The tank is at " << start_bbls << " bbls at the beginning of the reaction time." << endl;
	cout << "What is the level (inches above the datum plate) at " << start_bbls << " bbls based on the strapping chart?  " << endl;
	if (!readDouble(start_level)) return;   // input ended

	safe_fill = start_level - 1 - seal_dim;		// less 1 inch, less seal dimension
	hi_alarm = safe_fill + 1;					// safe fill plus 1 inch
	red_alarm = hi_alarm + 0.5;					// high alarm plus 1/2 inch
	hi_hi_alarm = shell_top - seal_dim;			// top of shell less seal dimension
	low_low_alarm = roof_float + 4;				// initial roof flotation plus 4 inches

	cout << "\n";
	cout << "Based on a flowrate of " << flowrate << " BPH and a " << react_min << " minute reaction time, the safe fill level should be at " << safe_fill << " inches" << endl;
	cout << "The High Alarm should be " << hi_alarm << " inches, the Redundant Alarm should be " << red_alarm << " inches," << endl;
	cout << "and the High-High alarm should be " << hi_hi_alarm << " inches." << endl;
	cout << "The Low-Low Alarm should be " << low_low_alarm << " inches." << endl;
	cout << "The Low Alarm is set by Operations and is not calculated here." << endl;
	if (hi_hi_alarm <= red_alarm)
	{
		cout << "\n*** CHECK INPUTS:  the High-High alarm is not above the Redundant alarm. ***" << endl;
	}
	cout << "\n";
	cout << "\n";
	cout << "                    ***NOTE:  LEVELS IN INCHES ABOVE DATUM PLATE***" << endl;
	cout << " *********************************"; printlevel(shell_top); cout << " Top of Shell" << endl;
	cout << " *                               *" << endl;
	cout << " *        |<-- Seal " << seal_dim << " in -->|" << endl;
	cout << " *                               *"; printlevel(hi_hi_alarm); cout << " High-High Alarm (Shell - Seal)" << endl;
	cout << " *                               *" << endl;
	cout << " *                               *"; printlevel(red_alarm); cout << " Redundant Alarm (High + 1/2 in)" << endl;
	cout << " *                               *"; printlevel(hi_alarm); cout << " High Alarm (Safe Fill + 1 in)" << endl;
	cout << " *                               *"; printlevel(safe_fill); cout << " Safe Fill" << endl;
	cout << " *                               *" << endl;
	cout << " *            EFR                *" << endl;
	cout << " *                               * <-- Low Alarm (set by Operations)" << endl;
	cout << " * |___________________________| *" << endl;
	cout << " *                               *"; printlevel(low_low_alarm); cout << " Low-Low Alarm (Roof Flotation + 4 in)" << endl;
	cout << " *                               *"; printlevel(roof_float); cout << " Roof Flotation" << endl;
	cout << " *********************************" << " <-- Low Suction (per strapping chart)" << endl;
	cout << "\n";
	cout << "                    ***NOTE:  VOLUMES IN BARRELS***" << endl;
	cout << "  Top of Shell volume " << shell_bbls << ", reaction volume " << react_bbls << ", volume at start of reaction " << start_bbls << endl;
	cout << "  Barrels at each alarm level come from the strapping chart." << endl;
	cout << "\n";
	cout << "\n";

}



void IFR()
{
	double flowrate, overflow_lvl, overflow_bbls, seal_dim, roof_float;
	int react_min;
	double react_bbls, start_bbls, start_level;
	double safe_fill, hi_alarm, red_alarm, hi_hi_alarm, low_low_alarm;

	// IFR reaction time default is 10 minutes (Alarm Level Guidance Document)
	// An EFR fitted with an aluminum dome is treated as an IFR.
	react_min = 10;

	cout << fixed << setprecision(3);
	cout << "\n" << endl;
	cout << "\n" << endl;
	cout << "                 *  *" << endl;
	cout << "             *         *" << endl;
	cout << "         *                *" << endl;
	cout << "     *                       *" << endl;
	cout << " *                               * <-- Overflow / Obstruction Level" << endl;
	cout << " *                               * <-- HI-HI" << endl;
	cout << " *                               * <-- Redundant" << endl;
	cout << " *              IFR              * <-- HI" << endl;
	cout << " *                               * <-- SF (Safe Fill)" << endl;
	cout << " *                               *" << endl;
	cout << " *                               * <-- Low Alarm (set by Operations)" << endl;
	cout << " * |___________________________| *" << endl;
	cout << " *                               * <-- LL (Low-Low)" << endl;
	cout << " *                               * <-- Roof Flotation" << endl;
	cout << " *********************************" << endl;
	cout << "\n";
	cout << "\n";
	cout << "Levels are entered in INCHES above the datum plate, from the strapping chart." << endl;
	cout << "(An EFR with an aluminum dome is an IFR.  Use the overflow or obstruction level, whichever is lower.)" << endl;
	cout << "What is the maximum flowrate (BPH) into this tank?  " << endl;
	if (!readDouble(flowrate)) return;   // input ended
	cout << "What is the overflow / obstruction level (inches above the datum plate) based on the strapping chart?  " << endl;
	if (!readDouble(overflow_lvl)) return;   // input ended
	cout << "What is the volume (Bbls) at the overflow / obstruction level based on the strapping chart?  " << endl;
	if (!readDouble(overflow_bbls)) return;   // input ended
	cout << "What is the seal dimension (inches, product level to the highest point on the floating roof)?  " << endl;
	if (!readDouble(seal_dim)) return;   // input ended
	cout << "What is the initial roof flotation level (inches above the datum plate) based on the strapping chart?  " << endl;
	if (!readDouble(roof_float)) return;   // input ended

	// Volume filling while the operator reacts, then back it off the overflow volume
	react_bbls = (flowrate / 60) * react_min;
	start_bbls = overflow_bbls - react_bbls;
	cout << "In " << react_min << " minutes at " << flowrate << " BPH the tank takes on " << react_bbls << " bbls." << endl;
	cout << "The tank is at " << start_bbls << " bbls at the beginning of the reaction time." << endl;
	cout << "What is the level (inches above the datum plate) at " << start_bbls << " bbls based on the strapping chart?  " << endl;
	if (!readDouble(start_level)) return;   // input ended

	safe_fill = start_level - 1 - seal_dim;		// less 1 inch, less seal dimension
	hi_alarm = safe_fill + 1;					// safe fill plus 1 inch
	red_alarm = hi_alarm + 0.5;					// high alarm plus 1/2 inch
	hi_hi_alarm = overflow_lvl - seal_dim;		// overflow level less seal dimension
	low_low_alarm = roof_float + 4;				// initial roof flotation plus 4 inches

	cout << "\n";
	cout << "Based on a flowrate of " << flowrate << " BPH and a " << react_min << " minute reaction time, the safe fill level should be at " << safe_fill << " inches" << endl;
	cout << "The High Alarm should be " << hi_alarm << " inches, the Redundant Alarm should be " << red_alarm << " inches," << endl;
	cout << "and the High-High alarm should be " << hi_hi_alarm << " inches." << endl;
	cout << "The Low-Low Alarm should be " << low_low_alarm << " inches." << endl;
	cout << "The Low Alarm is set by Operations and is not calculated here." << endl;
	if (hi_hi_alarm <= red_alarm)
	{
		cout << "\n*** CHECK INPUTS:  the High-High alarm is not above the Redundant alarm. ***" << endl;
	}
	cout << "\n";
	cout << "\n";
	cout << "                    ***NOTE:  LEVELS IN INCHES ABOVE DATUM PLATE***" << endl;
	cout << "                 *  *" << endl;
	cout << "             *         *" << endl;
	cout << "         *                *" << endl;
	cout << "     *                       *" << endl;
	cout << " *                               *"; printlevel(overflow_lvl); cout << " Overflow / Obstruction Level" << endl;
	cout << " *        |<-- Seal " << seal_dim << " in -->|" << endl;
	cout << " *                               *"; printlevel(hi_hi_alarm); cout << " High-High Alarm (Overflow - Seal)" << endl;
	cout << " *                               *" << endl;
	cout << " *                               *"; printlevel(red_alarm); cout << " Redundant Alarm (High + 1/2 in)" << endl;
	cout << " *              IFR              *"; printlevel(hi_alarm); cout << " High Alarm (Safe Fill + 1 in)" << endl;
	cout << " *                               *"; printlevel(safe_fill); cout << " Safe Fill" << endl;
	cout << " *                               *" << endl;
	cout << " *                               * <-- Low Alarm (set by Operations)" << endl;
	cout << " * |___________________________| *" << endl;
	cout << " *                               *"; printlevel(low_low_alarm); cout << " Low-Low Alarm (Roof Flotation + 4 in)" << endl;
	cout << " *                               *"; printlevel(roof_float); cout << " Roof Flotation" << endl;
	cout << " *********************************" << " <-- Low Suction (per strapping chart)" << endl;
	cout << "\n";
	cout << "                    ***NOTE:  VOLUMES IN BARRELS***" << endl;
	cout << "  Overflow volume " << overflow_bbls << ", reaction volume " << react_bbls << ", volume at start of reaction " << start_bbls << endl;
	cout << "  Barrels at each alarm level come from the strapping chart." << endl;
	cout << "\n";
	cout << "\n";

}



void CONE()
{
	int flowrate, shell_bbls, lose_suction, safe_fill, hi_alarm, hi_hi_alarm, low_alarm;

	cout << "\n" << endl;
	cout << "\n" << endl;
	cout << "                 *  *" << endl;
	cout << "             *         *" << endl;
	cout << "         *                *" << endl;
	cout << "     *                       *" << endl;
	cout << " *                               * <-- Shell Capacity" << endl;
	cout << " *                               *" << endl;
	cout << " *                               * <-- HI-HI Alarm" << endl;
	cout << " *              CONE             * <-- HI-Alarm" << endl;
	cout << " *                               * <-- Safe Fill" << endl;
	cout << " *                               *" << endl;
	cout << " *                               *" << endl;
	cout << " *                               *" << endl;
	cout << " *                               *" << endl;
	cout << " *                               * <-- Low Alarm" << endl;
	cout << " *                               * <-- Lose Suction" << endl;
	cout << " *********************************" << endl;
	cout << "\n";
	cout << "\n";
	cout << "What is the shell capacity (Bbls) based on the strapping chart?  " << endl;
	if (!readInt(shell_bbls)) return;   // input ended
	cout << "What is the maximum flowrate (BPH) into this tank?  " << endl;
	if (!readInt(flowrate)) return;   // input ended
	cout << "What is the lose suction level (Bbls) based on the strapping chart? " << endl;
	if (!readInt(lose_suction)) return;   // input ended
	safe_fill = shell_bbls - (flowrate * 15) / 60;
	hi_alarm = safe_fill + (flowrate * 5) / 60;
	hi_hi_alarm = hi_alarm + (flowrate * 5) / 60;
	low_alarm = lose_suction + (flowrate * 5) / 60;
	cout << "Based on an hourly flow rate of " << flowrate << " and a shell capacity of " << shell_bbls << " bbls, the safe fill level should be at " << safe_fill << " bbls" << endl;
	cout << "The High Alarm should be " << hi_alarm << " bbls,the High-High alarm should be " << hi_hi_alarm << " bbls." << endl;
	cout << "Finally, the Low Alarm should be " << low_alarm << " bbls." << endl;
	cout << "\n";
	cout << "\n";
	cout << "                 *  *" << endl;
	cout << "             *         *" << endl;
	cout << "         *                *" << endl;
	cout << "     *                       *" << endl;
	cout << " *                               * <-- Shell Capacity " << shell_bbls << endl;
	cout << " *                               *" << endl;
	cout << " *                        5min   * <-- Hi-Hi Alarm " << hi_hi_alarm << endl;
	cout << " *                        5min   * <-- Hi-Alarm " << hi_alarm << endl;
	cout << " *                       15min   * <-- Safe Fill " << safe_fill << endl;
	cout << " *                               *" << endl;
	cout << " *                               *" << endl;
	cout << " *                               *" << endl;
	cout << " *                               *" << endl;
	cout << " *                       5min    * <-- Low Alarm " << low_alarm << endl;
	cout << " *                               * <-- Lose Suction " << lose_suction << endl;
	cout << " *********************************" << endl;

}



void feetinches(double inches)
{
	// Prints inches as feet-inches to the nearest 1/8 inch, ex. 42'-9 3/8"
	if (inches < 0)
	{
		cout << "below datum";
		return;
	}
	int eighths = (int)(inches * 8 + 0.5);
	int feet = eighths / 96;
	int rem = eighths % 96;
	int whole = rem / 8;
	int frac = rem % 8;
	cout << feet << "'-" << whole;
	if (frac > 0)
	{
		int num = frac, den = 8;
		while (num % 2 == 0)
		{
			num = num / 2;
			den = den / 2;
		}
		cout << " " << num << "/" << den;
	}
	cout << "\"";
}


void printlevel(double inches)
{
	cout << " <-- " << inches << " in (";
	feetinches(inches);
	cout << ")";
}
