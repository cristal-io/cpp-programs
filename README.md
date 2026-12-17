# Marcos Cristal — C++ Programs

Console programs by Marcos Cristal. Each program is in its own folder and can be opened or built on its own.

## Programs

### Tank Alarm Calculator — `tank-alarm-calculator/`

**Version 3.1.** Calculates tank alarm levels from flow rate and strapping-chart data for three roof types:

- **EFR** — external floating roof (4-minute reaction time)
- **IFR** — internal floating roof, including an EFR fitted with an aluminum dome (10-minute reaction time)
- **CR** — cone roof, no floater (safe fill, high, high-high, and low alarms in barrels)

EFR and IFR levels are inches above the datum plate. The program prints safe fill, high, redundant, high-high, and low-low, and it warns when high-high is not above the redundant alarm. The low alarm is left for Operations.

| File | Role |
| --- | --- |
| `TANK_CALCULATOR.cpp` | C++ source, Version 3.1 |
| `TANK_CALCULATOR.py` | Python 3 port of the same calculator |
| `TANK_TYPE.txt` | Tank-type reference list (EFR, IFR, cone roof) |

### Roth IRA Calculator — `roth-ira-calculator/`

`ROTH_IRA_CALC.cpp` is a 2023 Roth IRA calculator. It prints a banner and asks for filing status: single, married filing jointly, or married filing separately. `single`, `joint`, and `seperate` are stub functions.

### Point of Sale — `point-of-sale/`

`POS_FINAL_CRISTAL.cpp` is the Cristal Point of Sale system, Version 1.0 (May 2022). The main menu offers Customer, Administrator, and Exit.

- **Customer** reads the product list and can order enchiladas, tacos, burritos, and tamales. A finished order is printed and written to `invoice.txt`.
- **Administrator** prints the current menu.
- `Product.txt` stores product number, quantity on hand, description, and price.

Run it with the working directory set to `point-of-sale/`. The program opens the product file as `product.txt`. On Windows that name matches `Product.txt`.

### Freight Charges — `freight-charges/`

`Freight_Charges.cpp` quotes a shipment. The base charge is $100 up to 250 lb. Weight above 250 lb adds $5 per pound. Distance outside a 30-mile radius adds $0.50 per mile. It asks for miles, then weight, and prints the combined charge.

### Progressive Tax — `progressive-tax/`

`Progressive_Tax_Program.cpp` prints an eight-bracket table, from 15.750% on $0–$20,000 through 50.750% above $170,000, then asks for annual income. For income from $0 to $20,000 it prints the tax on that bracket.

## Compiling and running

Each C++ program is a single file. It reads from the keyboard and writes to the screen.

### Visual Studio

1. **File → New → Project → Empty Project** (C++).
2. Add that folder's `.cpp` file to the project.
3. For Point of Sale, set **Debugging → Working Directory** to the `point-of-sale` folder so `Product.txt` is found.
4. Build and run with **F5** (debug) or **Ctrl+F5** (run without debugging).

`.gitignore` keeps Visual Studio build output out of the repository: `.vs/`, `x64/`, `x86/`, `Debug/`, `Release/`, `*.exe`, `*.obj`, `*.pdb`, `*.ilk`, `*.tlog`, `*.user`, `*.suo`, `*.ipch`, and the usual related files. Solution and project files (`*.sln`, `*.vcxproj`) are not ignored.

### g++

From the program's folder:

```bash
g++ -std=c++17 -o tank TANK_CALCULATOR.cpp
./tank
```

Swap in `ROTH_IRA_CALC.cpp`, `POS_FINAL_CRISTAL.cpp`, `Freight_Charges.cpp`, or `Progressive_Tax_Program.cpp` the same way.

Python port of the tank calculator:

```bash
python3 TANK_CALCULATOR.py
```

Checked with g++ 13.3 (`-std=c++17`): `TANK_CALCULATOR.cpp`, `Freight_Charges.cpp`, and `Progressive_Tax_Program.cpp` compile, link, and run. At the default warning level they report nothing. `TANK_CALCULATOR.cpp` is also clean with `-Wall -Wextra -pedantic`. With those extra flags, `Freight_Charges.cpp` warns about misleading indentation on an `else` and two unused variables, and `Progressive_Tax_Program.cpp` warns about unused bracket variables. The sources were left unchanged.

### Compiler notes

`ROTH_IRA_CALC.cpp` compiles with no errors and no warnings under `g++ -std=c++17 -Wall -Wextra -pedantic`.

`POS_FINAL_CRISTAL.cpp` compiles and links with g++ 13. With warnings enabled it reports diagnostics that are already in the source:

- `customerMenu` calls `main()`. ISO C++ does not allow that (`-Wpedantic`: taking the address of `::main`).
- In `placeorder`, each product `case` falls through into the next (`-Wimplicit-fallthrough`) because those cases have no `break`.
- `placeorder` and `adminMenu` declare several variables that are never used.
