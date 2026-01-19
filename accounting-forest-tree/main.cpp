/*------------------------------------------------------------------------------
  File: main.cpp
  Author: Maya Halabi
  Project: Lebanese Financial Accounts System
  Description:
      Provides a console-based menu interface for interacting with the
      ForestTree system. Allows users to:
        - create/delete accounts,
        - add/remove transactions,
        - search for accounts,
        - generate individual reports,
        - export the full chart of accounts.

  Notes:
      - Handles input validation and user-friendly messaging.
      - Communicates directly with ForestTree for all operations.

  Last Modified: November 2025
------------------------------------------------------------------------------*/

#include <iostream>
#include <limits>
#include <string>
#include "ForestTree.h"
#include "Transaction.h"

using namespace std;

/*-----------------------------------------------------------------------
  Purpose: Entry point for the Lebanese Financial Accounts System.
           Provides a menu interface to:
             - manage accounts,
             - manage transactions,
             - search and report on accounts,
             - export the chart of accounts.
  Precondition: Required data files (e.g., accountswithspace.txt) exist.
  Postcondition: User interacts via console until selecting Exit (9).
-----------------------------------------------------------------------*/
int main() {
    ForestTree tree;

    // Load initial accounts from file
    string accountsFile = "C:\\Users\\mayam\\Downloads\\Project\\accountswithspace.txt";
    tree.loadFromFile(accountsFile);

    int choice = -1;
    string input;

    while (choice != 9) {
        cout << "\n===== Lebanese Financial Accounts System =====\n";
        cout << "1. Create new account\n";
        cout << "2. Delete existing account\n";
        cout << "3. Add transaction\n";
        cout << "4. Delete transaction\n";
        cout << "5. Search for an account\n";
        cout << "6. Generate detailed account report\n";
        cout << "7. Export full chart of accounts\n";
        cout << "8. Show all transactions for an account\n";
        cout << "9. Exit program\n";
        cout << "Select an option (1-9): ";

        // Read menu choice as string to avoid input issues
        getline(cin, input);
        if (input.empty()) continue;

        try {
            choice = stoi(input);
        } catch (...) {
            cout << "Invalid choice. Please enter a number.\n";
            continue;
        }

        switch (choice) {

        // ---------- CREATE ACCOUNT ----------
        case 1: {
            string num, desc, balStr;
            double bal = 0;

            cout << "Enter new account number: ";
            getline(cin, num);

            cout << "Enter account description: ";
            getline(cin, desc);

            cout << "Enter initial balance: ";
            getline(cin, balStr);
            try { bal = stod(balStr); } catch (...) { bal = 0; }

            if (tree.addAccount(num, desc, bal))
                cout << "Account created successfully.\n";
            else
                cout << "Failed to create account.\n";
            break;
        }

        // ---------- DELETE ACCOUNT ----------
        case 2: {
            string num;
            cout << "Enter account number to delete: ";
            getline(cin, num);

            if (tree.removeAccount(num))
                cout << "Account deleted.\n";
            else
                cout << "Failed to delete account.\n";
            break;
        }

        // ---------- ADD TRANSACTION ----------
        case 3: {
            string num;
            cout << "Enter account number: ";
            getline(cin, num);

            Transaction tr;
            cin >> tr;
            cin.ignore(1000, '\n');

            if (tree.addTransactionToAccount(num, tr))
                cout << "Transaction added.\n";
            else
                cout << "Failed to add transaction.\n";
            break;
        }

        // ---------- REMOVE TRANSACTION ----------
        case 4: {
            string num, idxStr;
            size_t index = 0;

            cout << "Enter account number: ";
            getline(cin, num);

            tree.printAccountTransactions(num);

            cout << "Enter transaction index to delete: ";
            getline(cin, idxStr);
            try { index = stoi(idxStr); } catch (...) { index = 0; }

            if (tree.removeTransactionFromAccount(num, index))
                cout << "Transaction removed.\n";
            else
                cout << "Failed to remove transaction.\n";
            break;
        }

        // ---------- SEARCH ACCOUNT ----------
        case 5: {
            string num;
            cout << "Enter account number to search: ";
            getline(cin, num);

            tree.searchAndShow(num);
            break;
        }

        // ---------- PRINT REPORT ----------
        case 6: {
            string num;
            cout << "Enter account number: ";
            getline(cin, num);

            tree.printAccountReportToFile(num);
            break;
        }

        // ---------- FULL FOREST ----------
        case 7:
            // Export full chart of accounts to dated file
            tree.printForestToDatedFile();
            break;

        // ---------- SHOW TRANSACTIONS ----------
        case 8: {
            string num;
            cout << "Enter account number: ";
            getline(cin, num);

            tree.printAccountTransactions(num);
            break;
        }

        // ---------- EXIT ----------
        case 9:
            cout << "Goodbye!\n";
            break;

        // ---------- INVALID ----------
        default:
            cout << "Invalid option. Please choose between 1 and 9.\n";
        }
    }

    return 0;
}