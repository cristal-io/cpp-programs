#****************************
# Program:  TANK ALARM CALCULATOR
# Author:   Marcos Cristal
# Version 3.0 Python
# Date:     December 2026
#
# Python port of TANK_CALCULATOR_v3.cpp (C++ Version 3.0).
# The structure, names, prompts, diagrams and output text follow the C++
# file on purpose so the two can be read side by side.  Comments that start
# with "C++ vs Python" point out where the two languages differ.
#
# Run it with:   python3 TANK_CALCULATOR.py      (Windows:  py TANK_CALCULATOR.py)
#****************************

# C++ vs Python:  "#include <iostream>", <iomanip> and <fstream> are not needed.
# print() and input() are built into Python, so this program has no imports.
# "using namespace std;" and the function prototypes at the top of the C++
# file are also not needed.  Python only needs a function to be defined
# before it is CALLED (main() runs at the very bottom), not before it is
# written in the file.


def read_float():
    # C++ vs Python:  in C++ "cin >> flowrate;" reads a number straight into a
    # variable that was declared as a double.  Python's input() always hands
    # back TEXT (a str), so we convert it with float().
    # If the text is not a number, C++ quietly stores 0 and keeps going.
    # Python raises ValueError instead, so here we ask again.
    while True:
        try:
            return float(input())
        except ValueError:
            print("Please enter a number:  ")
        except EOFError:
            return 0.0      # no more input; C++'s failed cin also leaves 0


def read_int():
    # Same idea for an int variable.  int(float(text)) accepts "3000.5" and
    # drops the .5.  (C++ would read the 3000, leave ".5" in the input and
    # then fail on the NEXT cin, so this is one place where Python is
    # friendlier.  It only matters if someone types a decimal into a
    # whole-number question.)
    return int(read_float())


def trunc_div(a, b):
    # C++ vs Python:  "/" between two ints in C++ is INTEGER division and cuts
    # off the decimals toward zero.  In Python "/" always gives a float, so
    # integer division is "//".  For positive numbers "//" gives exactly the
    # C++ answer, e.g. 3000 * 15 // 60 = 750.  The two only disagree for
    # negative numbers (C++ -7/2 = -3, Python -7//2 = -4), so this small
    # helper keeps the C++ answer even then.
    q = abs(a) // abs(b)
    return q if (a >= 0) == (b >= 0) else -q


def main():
    # C++ vs Python:  no "int choice;" declaration.  Python variables are
    # created the first time you assign to them.

    # C++ vs Python:  cout << "\n" << endl;  prints two newlines (the "\n" and
    # then the endl).  print() adds one newline at the end by itself, so
    # print("\n") also prints two.
    print("\n")
    print(" *********************************")
    print(" *Program:  TANK ALARM CALCULATOR*")
    print(" *    Author:  Marcos Cristal    *")
    print(" *         Version 3.0           *")
    print(" *      Date:  December 2026     *")
    print(" *********************************")
    print()                     # cout << "\n";  (one blank line)
    print("             ***                 ")
    print()

    # Static Menu //
    print(" =================================")
    print(" Type    | Description           |")
    print(" (1) EFR   External Floating Roof")
    print(" (2) IFR   Internal Floating Roof")
    print(" (3) CR    Cone Roof - No Floater")
    print(" (4) EXIT                        ")
    print(" =================================\n")

    print(" Choose tank roof type or EXIT:  ", end="")  # no endl in the C++ either, so no newline
    # C++ vs Python:  "cin >> choice;" becomes input() + int().  If the user
    # types something that is not a whole number, C++ ends up with choice = 0,
    # which lands in the "default:" branch, so we do the same.
    try:
        choice = int(input())
    except (ValueError, EOFError):
        choice = 0

    # C++ vs Python:  the C++ "switch (choice)" with "case 1: ... break;" is
    # an if / elif / else chain here (Python 3.10+ also has "match", but
    # if / elif works on every version).  No "break" is needed: only the
    # matching branch runs.
    if choice == 1:
        efr()
    elif choice == 2:
        ifr()
    elif choice == 3:
        cone()
    elif choice == 4:
        print("\n\nExiting TANK ALARM CALCULATOR.")
    else:                                       # same job as "default:"
        # end="" because the C++ line has no endl (no newline at the end).
        print("\n\nInvalid choice.  Please choose again.", end="")

    # C++ vs Python:  no "return 0;".  Python ends the program on its own.


def efr():
    # C++ vs Python:  no list of declarations ("double flowrate, shell_top...")
    # at the top.  Each variable is created where it first gets a value.

    # EFR reaction time default is 4 minutes (Alarm Level Guidance Document)
    react_min = 4

    # C++ vs Python:  C++ needs "cout << fixed << setprecision(3);" once to
    # show every double with 3 decimals.  Python has no such switch; each
    # number is formatted where it is printed with an f-string:
    # f"{value:.3f}" means "value as a fixed number with 3 decimals".
    # Whole numbers like react_min are printed with plain {react_min}.
    print("\n")
    print("\n")
    print(" *********************************")
    print(" *                               * <-- Top of Shell")
    print(" *                               * <-- HI-HI")
    print(" *                               * <-- Redundant")
    print(" *            EFR                * <-- HI")
    print(" *                               * <-- SF (Safe Fill)")
    print(" *                               *")
    print(" *                               * <-- Low Alarm (set by Operations)")
    print(" * |___________________________| *")
    print(" *                               * <-- LL (Low-Low)")
    print(" *                               * <-- Roof Flotation")
    print(" *********************************")
    print()
    print()
    print("Levels are entered in INCHES above the datum plate, from the strapping chart.")
    print("What is the maximum flowrate (BPH) into this tank?  ")
    flowrate = read_float()
    print("What is the top of tank shell level (inches above the datum plate) based on the strapping chart?  ")
    shell_top = read_float()
    print("What is the volume (Bbls) at the top of tank shell based on the strapping chart?  ")
    shell_bbls = read_float()
    print("What is the seal dimension (inches, product level to the top of the secondary seal)?  ")
    seal_dim = read_float()
    print("What is the initial roof flotation level (inches above the datum plate) based on the strapping chart?  ")
    roof_float = read_float()

    # Volume filling while the operator reacts, then back it off the shell volume
    # C++ vs Python:  flowrate is a float here, so "/" is a normal decimal divide, same as C++ doubles.
    react_bbls = (flowrate / 60) * react_min
    start_bbls = shell_bbls - react_bbls
    print(f"In {react_min} minutes at {flowrate:.3f} BPH the tank takes on {react_bbls:.3f} bbls.")
    print(f"The tank is at {start_bbls:.3f} bbls at the beginning of the reaction time.")
    print(f"What is the level (inches above the datum plate) at {start_bbls:.3f} bbls based on the strapping chart?  ")
    start_level = read_float()

    safe_fill = start_level - 1 - seal_dim      # less 1 inch, less seal dimension
    hi_alarm = safe_fill + 1                    # safe fill plus 1 inch
    red_alarm = hi_alarm + 0.5                  # high alarm plus 1/2 inch
    hi_hi_alarm = shell_top - seal_dim          # top of shell less seal dimension
    low_low_alarm = roof_float + 4              # initial roof flotation plus 4 inches

    print()
    print(f"Based on a flowrate of {flowrate:.3f} BPH and a {react_min} minute reaction time, the safe fill level should be at {safe_fill:.3f} inches")
    print(f"The High Alarm should be {hi_alarm:.3f} inches, the Redundant Alarm should be {red_alarm:.3f} inches,")
    print(f"and the High-High alarm should be {hi_hi_alarm:.3f} inches.")
    print(f"The Low-Low Alarm should be {low_low_alarm:.3f} inches.")
    print("The Low Alarm is set by Operations and is not calculated here.")
    # C++ vs Python:  no parentheses or braces needed around the condition.
    # The colon and the indentation (4 spaces) mark what is inside the if.
    if hi_hi_alarm <= red_alarm:
        print("\n*** CHECK INPUTS:  the High-High alarm is not above the Redundant alarm. ***")
    print()
    print()
    print("                    ***NOTE:  LEVELS IN INCHES ABOVE DATUM PLATE***")
    # C++ vs Python:  these C++ lines print a piece, call printlevel(), then
    # print the rest of the line.  print() adds a newline every time, so the
    # pieces that are NOT the end of a line use end="" to skip the newline.
    print(" *********************************", end=""); printlevel(shell_top); print(" Top of Shell")
    print(" *                               *")
    print(f" *        |<-- Seal {seal_dim:.3f} in -->|")
    print(" *                               *", end=""); printlevel(hi_hi_alarm); print(" High-High Alarm (Shell - Seal)")
    print(" *                               *")
    print(" *                               *", end=""); printlevel(red_alarm); print(" Redundant Alarm (High + 1/2 in)")
    print(" *                               *", end=""); printlevel(hi_alarm); print(" High Alarm (Safe Fill + 1 in)")
    print(" *                               *", end=""); printlevel(safe_fill); print(" Safe Fill")
    print(" *                               *")
    print(" *            EFR                *")
    print(" *                               * <-- Low Alarm (set by Operations)")
    print(" * |___________________________| *")
    print(" *                               *", end=""); printlevel(low_low_alarm); print(" Low-Low Alarm (Roof Flotation + 4 in)")
    print(" *                               *", end=""); printlevel(roof_float); print(" Roof Flotation")
    print(" *********************************" + " <-- Low Suction (per strapping chart)")
    print()
    print("                    ***NOTE:  VOLUMES IN BARRELS***")
    print(f"  Top of Shell volume {shell_bbls:.3f}, reaction volume {react_bbls:.3f}, volume at start of reaction {start_bbls:.3f}")
    print("  Barrels at each alarm level come from the strapping chart.")
    print()
    print()


def ifr():
    # IFR reaction time default is 10 minutes (Alarm Level Guidance Document)
    # An EFR fitted with an aluminum dome is treated as an IFR.
    react_min = 10

    print("\n")
    print("\n")
    print("                 *  *")
    print("             *         *")
    print("         *                *")
    print("     *                       *")
    print(" *                               * <-- Overflow / Obstruction Level")
    print(" *                               * <-- HI-HI")
    print(" *                               * <-- Redundant")
    print(" *              IFR              * <-- HI")
    print(" *                               * <-- SF (Safe Fill)")
    print(" *                               *")
    print(" *                               * <-- Low Alarm (set by Operations)")
    print(" * |___________________________| *")
    print(" *                               * <-- LL (Low-Low)")
    print(" *                               * <-- Roof Flotation")
    print(" *********************************")
    print()
    print()
    print("Levels are entered in INCHES above the datum plate, from the strapping chart.")
    print("(An EFR with an aluminum dome is an IFR.  Use the overflow or obstruction level, whichever is lower.)")
    print("What is the maximum flowrate (BPH) into this tank?  ")
    flowrate = read_float()
    print("What is the overflow / obstruction level (inches above the datum plate) based on the strapping chart?  ")
    overflow_lvl = read_float()
    print("What is the volume (Bbls) at the overflow / obstruction level based on the strapping chart?  ")
    overflow_bbls = read_float()
    print("What is the seal dimension (inches, product level to the highest point on the floating roof)?  ")
    seal_dim = read_float()
    print("What is the initial roof flotation level (inches above the datum plate) based on the strapping chart?  ")
    roof_float = read_float()

    # Volume filling while the operator reacts, then back it off the overflow volume
    react_bbls = (flowrate / 60) * react_min
    start_bbls = overflow_bbls - react_bbls
    print(f"In {react_min} minutes at {flowrate:.3f} BPH the tank takes on {react_bbls:.3f} bbls.")
    print(f"The tank is at {start_bbls:.3f} bbls at the beginning of the reaction time.")
    print(f"What is the level (inches above the datum plate) at {start_bbls:.3f} bbls based on the strapping chart?  ")
    start_level = read_float()

    safe_fill = start_level - 1 - seal_dim      # less 1 inch, less seal dimension
    hi_alarm = safe_fill + 1                    # safe fill plus 1 inch
    red_alarm = hi_alarm + 0.5                  # high alarm plus 1/2 inch
    hi_hi_alarm = overflow_lvl - seal_dim       # overflow level less seal dimension
    low_low_alarm = roof_float + 4              # initial roof flotation plus 4 inches

    print()
    print(f"Based on a flowrate of {flowrate:.3f} BPH and a {react_min} minute reaction time, the safe fill level should be at {safe_fill:.3f} inches")
    print(f"The High Alarm should be {hi_alarm:.3f} inches, the Redundant Alarm should be {red_alarm:.3f} inches,")
    print(f"and the High-High alarm should be {hi_hi_alarm:.3f} inches.")
    print(f"The Low-Low Alarm should be {low_low_alarm:.3f} inches.")
    print("The Low Alarm is set by Operations and is not calculated here.")
    if hi_hi_alarm <= red_alarm:
        print("\n*** CHECK INPUTS:  the High-High alarm is not above the Redundant alarm. ***")
    print()
    print()
    print("                    ***NOTE:  LEVELS IN INCHES ABOVE DATUM PLATE***")
    print("                 *  *")
    print("             *         *")
    print("         *                *")
    print("     *                       *")
    print(" *                               *", end=""); printlevel(overflow_lvl); print(" Overflow / Obstruction Level")
    print(f" *        |<-- Seal {seal_dim:.3f} in -->|")
    print(" *                               *", end=""); printlevel(hi_hi_alarm); print(" High-High Alarm (Overflow - Seal)")
    print(" *                               *")
    print(" *                               *", end=""); printlevel(red_alarm); print(" Redundant Alarm (High + 1/2 in)")
    print(" *              IFR              *", end=""); printlevel(hi_alarm); print(" High Alarm (Safe Fill + 1 in)")
    print(" *                               *", end=""); printlevel(safe_fill); print(" Safe Fill")
    print(" *                               *")
    print(" *                               * <-- Low Alarm (set by Operations)")
    print(" * |___________________________| *")
    print(" *                               *", end=""); printlevel(low_low_alarm); print(" Low-Low Alarm (Roof Flotation + 4 in)")
    print(" *                               *", end=""); printlevel(roof_float); print(" Roof Flotation")
    print(" *********************************" + " <-- Low Suction (per strapping chart)")
    print()
    print("                    ***NOTE:  VOLUMES IN BARRELS***")
    print(f"  Overflow volume {overflow_bbls:.3f}, reaction volume {react_bbls:.3f}, volume at start of reaction {start_bbls:.3f}")
    print("  Barrels at each alarm level come from the strapping chart.")
    print()
    print()


def cone():
    # Static Menu - Pull from TANK_TYPE.TXT //
    # (This function does not use "fixed" or setprecision in the C++ either:
    # every value here is a whole number, so none of them show decimals.)

    print("\n")
    print("\n")
    print("                 *  *")
    print("             *         *")
    print("         *                *")
    print("     *                       *")
    print(" *                               * <-- Shell Capacity")
    print(" *                               *")
    print(" *                               * <-- HI-HI Alarm")
    print(" *              CONE             * <-- HI-Alarm")
    print(" *                               * <-- Safe Fill")
    print(" *                               *")
    print(" *                               *")
    print(" *                               *")
    print(" *                               *")
    print(" *                               * <-- Low Alarm")
    print(" *                               * <-- Lose Suction")
    print(" *********************************")
    print()
    print()
    print("What is the shell capacity (Bbls) based on the strapping chart?  ")
    shell_bbls = read_int()
    print("What is the maximum flowrate (BPH) into this tank?  ")
    flowrate = read_int()
    print("What is the lose suction level (Bbls) based on the strapping chart? ")
    lose_suction = read_int()

    # C++ vs Python:  the C++ variables are all "int", so "(flowrate * 15) / 60"
    # drops the decimals (integer division).  Python needs "//" to do the
    # same (a plain "/" would give 12.5 instead of 12).  trunc_div() is "//"
    # that also matches C++ for negative numbers (see the helper above).
    safe_fill = shell_bbls - trunc_div(flowrate * 15, 60)
    hi_alarm = safe_fill + trunc_div(flowrate * 5, 60)
    hi_hi_alarm = hi_alarm + trunc_div(flowrate * 5, 60)
    low_alarm = lose_suction + trunc_div(flowrate * 5, 60)
    print(f"Based on an hourly flow rate of {flowrate} and a shell capacity of {shell_bbls} bbls, the safe fill level should be at {safe_fill} bbls")
    print(f"The High Alarm should be {hi_alarm} bbls,the High-High alarm should be {hi_hi_alarm} bbls.")
    print(f"Finally, the Low Alarm should be {low_alarm} bbls.")
    print()
    print()
    print("                 *  *")
    print("             *         *")
    print("         *                *")
    print("     *                       *")
    print(f" *                               * <-- Shell Capacity {shell_bbls}")
    print(" *                               *")
    print(f" *                        5min   * <-- Hi-Hi Alarm {hi_hi_alarm}")
    print(f" *                        5min   * <-- Hi-Alarm {hi_alarm}")
    print(f" *                       15min   * <-- Safe Fill {safe_fill}")
    print(" *                               *")
    print(" *                               *")
    print(" *                               *")
    print(" *                               *")
    print(f" *                       5min    * <-- Low Alarm {low_alarm}")
    print(f" *                               * <-- Lose Suction {lose_suction}")
    print(" *********************************")


def feetinches(inches):
    # Prints inches as feet-inches to the nearest 1/8 inch, ex. 42'-9 3/8"
    # (Every print here uses end="" so the pieces stay on one line, like cout.)
    if inches < 0:
        print("below datum", end="")
        return                                  # same as the C++ "return;"

    # C++ vs Python:  "(int)(x)" in C++ becomes int(x) in Python.  Both cut off
    # the decimals.  The "/" and "%" on ints in C++ become "//" and "%" here.
    eighths = int(inches * 8 + 0.5)
    feet = eighths // 96
    rem = eighths % 96
    whole = rem // 8
    frac = rem % 8
    print(f"{feet}'-{whole}", end="")
    if frac > 0:
        num = frac
        den = 8
        # Reduce the fraction, e.g. 4/8 -> 1/2, 6/8 -> 3/4
        while num % 2 == 0:
            num = num // 2
            den = den // 2
        print(f" {num}/{den}", end="")
    print('"', end="")


def printlevel(inches):
    print(f" <-- {inches:.3f} in (", end="")     # {inches:.3f} replaces cout << fixed << setprecision(3)
    feetinches(inches)
    print(")", end="")


# C++ vs Python:  C++ always starts at main().  Python runs the file from the
# top, so this "if" line is what starts the program.  It is true only when you
# run this file directly (python3 TANK_CALCULATOR.py) and false if another
# Python file imports it, which makes the functions reusable and testable.
if __name__ == "__main__":
    main()
