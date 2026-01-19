# Lebanese Financial Accounts System

## Overview
This project is a **console-based C++ application** that manages financial accounts using a hierarchical tree structure. It allows users to:

- Create and delete accounts with a parent-child relationship.
- Add and remove transactions (debit/credit) for each account.
- Automatically update balances in parent accounts when child accounts are modified.
- Search for accounts and generate detailed account reports.
- Export the full chart of accounts to a dated text file.

The system is designed for **modular, maintainable, and scalable financial account management**, making it suitable for educational purposes and small-scale financial tracking.

## Features
- **Hierarchical account management** using a forest/tree structure.
- **Transaction handling** with automatic propagation to parent accounts.
- **File import/export** to load accounts and generate reports.
- **Interactive console interface** for easy user interaction.

## Project Structure
- `Account.h` / `Account.cpp` – Account class with balance and transactions.
- `Transaction.h` / `Transaction.cpp` – Transaction class with amount, type, and note.
- `ForestTree.h` / `ForestTree.cpp` – Tree structure managing accounts and hierarchy.
- `main.cpp` – Console interface and menu system.
- Example data file: `accountswithspace.txt` (used for loading accounts).

## Technologies
- **C++ (OOP)** for core logic and data structures.
- **Standard Template Library (STL)** for vectors and file handling.
- **Console-based interface** for interaction with users.

## How to Run
1. Clone the repository: git clone https://github.com/<your-username>/<repository-name>.git
2. Open the project in your preferred C++ IDE (Visual Studio, Code::Blocks, CLion, etc.).
3. Build and run `main.cpp`.
4. Follow the menu prompts to manage accounts and transactions.

## Author
**Maya Halabi**  
Developed as part of personal projects for C++ programming and data structure practice.  
