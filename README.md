# ATM System (C++)

A console-based ATM application written in C++. It lets a client log in, withdraw money, deposit funds, and check their account balance. Account data and transaction updates are stored in a local text file.

## Features

- Client login screen
- Quick withdrawals:
  - 20, 50, 100, 200, 400, 600, 800, or 1000
- Normal withdrawals in multiples of 5
- Positive-value deposits
- Balance inquiry
- Transaction confirmation prompts
- Balance validation before withdrawal
- Persistent account updates in `clients.txt`

## Requirements

- A C++ compiler with C++11 support, such as `g++`
- macOS or Linux (the program uses the `clear` command)
- The shared header files located in the parent `HeaderFiles` directory:
  - `MyInputLibrary.h`
  - `StringLibrary.h`

## Build and Run

From the project directory:

```bash
g++ -std=c++11 ATM.cpp -o ATM
./ATM
```

The application reads and writes `clients.txt`, so run it from the project directory.

## Client Data

Client records are stored in `clients.txt` using the following format:

```text
account-number#//#pin#//#name#//#phone#//#balance
```

Example:

```text
A000#//#0000#//#Example Client#//#0000000000#//#1000.000000
```

Use only sample or fictional data in a public repository. Do not commit real customer information.

## Project Structure

```text
ATM-C8/
├── ATM.cpp       # ATM application source code
├── ATM           # Compiled executable
├── clients.txt   # Local client database
└── README.md     # Project documentation
```

## How to Use

1. Start the application.
2. Enter an account number and PIN at the login screen.
3. Select an option from the main menu.
4. Confirm transactions when prompted.
5. Choose **Logout** to end the current session.

## Notes

- The project is intended for learning and demonstration purposes.
- The application uses a plain-text file instead of a database.
- For a production system, use encrypted authentication, secure database storage, and proper transaction logging.
