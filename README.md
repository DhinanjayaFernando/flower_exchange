# Flower Exchange (LSEG)

A simple C++17 matching engine for a small set of flower instruments. It reads orders from a CSV file and produces an execution report CSV.

## Requirements

- C++17 compiler (`g++` works)
- (Optional) CMake 3.10+

## Build and run (g++)

From the project folder:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic -o flower_exchange.exe main.cpp ExchangeApp.cpp OrderBook.cpp Order.cpp CSVReader.cpp
.\flower_exchange.exe .\orders.csv .\execution_rep.csv
```

If you omit arguments, it defaults to:
- input: `orders.csv`
- output: `execution_rep.csv`

## Build and run (CMake on Windows with MSYS2/MinGW)

If CMake tries to use `nmake` and fails, configure with the MinGW generator and point CMake at MSYS2 `gcc/g++`:

```powershell
cmake -S . -B build_mingw -G "MinGW Makefiles" -DCMAKE_C_COMPILER="C:/msys64/ucrt64/bin/gcc.exe" -DCMAKE_CXX_COMPILER="C:/msys64/ucrt64/bin/g++.exe" -DCMAKE_BUILD_TYPE=Release
cmake --build build_mingw --config Release
.\build_mingw\flower_exchange.exe .\orders.csv .\execution_rep.csv
```

## Input format

The input CSV is expected to contain a header row, followed by rows with 5 fields:

1. Client Order ID
2. Instrument (one of `Rose`, `Lavender`, `Lotus`, `Tulip`, `Orchid`)
3. Side (`1` = Buy, `2` = Sell)
4. Price (must be `> 0`)
5. Quantity (must be in `[10, 1000]` and a multiple of `10`)

Invalid rows/orders are rejected and appear in the execution report with a rejection reason.

## Output format

The program writes an execution report CSV with header:

`Client Order ID,Order ID,Instrument,Side,Price,Quantity,Status,Reason,Transaction Time`

Status values:
- `0` = New
- `1` = Rejected
- `2` = Fill
- `3` = PFill

## Project files

- `main.cpp`: reads input CSV, runs matching engine, writes output CSV
- `ExchangeApp.*`: validates orders and routes to instrument order books
- `OrderBook.*`: price-time matching logic per instrument
- `Order.*`: order model + order id + timestamp helpers
- `CSVReader.*`: basic CSV parsing and trimming
- `CMakeLists.txt`: CMake build definition

