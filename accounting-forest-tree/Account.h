/*------------------------------------------------------------------------------
  File: Account.h
  Authors: Maya Halabi, Reem El Hassan, Mira Mheish
  Project: Lebanese Financial Accounts System
  Description:
      Defines the Account class used to model individual accounting items in
      the Lebanese Chart of Accounts. Each account stores its number,
      description, running balance, and all associated transactions.

  Responsibilities:
      - Store and manage account-level financial data.
      - Maintain transaction list.
      - Automatically update balance when transactions are added/removed.

  Last Modified: November 2025
------------------------------------------------------------------------------*/

#ifndef ACCOUNT_H
#define ACCOUNT_H

/* Account.h -------------------------------------------------------------------

   This header file defines the Account class, which represents a single account
   in the Chart of Accounts. An Account stores:
      - An account number (1–6 digits),
      - A description,
      - A running balance,
      - A list of associated transactions (journal vouchers).

   Basic capabilities:
     - Retrieve and update account information.
     - Add and remove transactions.
     - Automatically adjust the account balance based on transactions.

-------------------------------------------------------------------------------*/

#include <string>
#include <vector>
#include "Transaction.h"
using namespace std;

class Account {
private:
    string number;               // Account number (1 to 6 digits)
    string description;          // Account title or textual description
    double balance;              // Current running balance
    vector<Transaction> jvs;     // List of all posted transactions

public:

    //-- Constructors ---------------------------------------------------------

    Account();
    /*------------------------------------------------------------------------
      Purpose:
         Default constructor that builds an empty Account with:
            - empty account number,
            - empty description,
            - balance = 0.0,
            - no transactions.

      Precondition:  None.
      Postcondition:
         - Account object is initialized with default values.
    ------------------------------------------------------------------------*/

    Account(const string& num, const string& desc, double bal = 0.0);
    /*------------------------------------------------------------------------
      Purpose:
         Constructs an Account initialized with specified number, description,
         and optional starting balance.

      Precondition:
         - num and desc are valid strings.
         - bal is a valid numeric value.

      Postcondition:
         - number      = num
         - description = desc
         - balance     = bal
         - jvs         is empty
    ------------------------------------------------------------------------*/


    //-- Accessor Functions ---------------------------------------------------

    const string& getNumber() const;
    /*------------------------------------------------------------------------
      Purpose:
         Returns the account number.
      Precondition:  None.
      Postcondition:
         - Returns reference to number.
    ------------------------------------------------------------------------*/

    const string& getDescription() const;
    /*------------------------------------------------------------------------
      Purpose:
         Returns the account description.
      Precondition:  None.
      Postcondition:
         - Returns reference to description.
    ------------------------------------------------------------------------*/

    double getBalance() const;
    /*------------------------------------------------------------------------
      Purpose:
         Returns the current balance of this account.
      Precondition:  None.
      Postcondition:
         - Returns balance.
    ------------------------------------------------------------------------*/

    const vector<Transaction>& getTransactions() const;
    /*------------------------------------------------------------------------
      Purpose:
         Provides read-only access to the transaction list.
      Precondition:  None.
      Postcondition:
         - Returns constant reference to vector<Transaction>.
    ------------------------------------------------------------------------*/


    //-- Mutator Functions ----------------------------------------------------

    void setNumber(const string& num);
    /*------------------------------------------------------------------------
      Purpose:
         Updates the account number.
      Precondition:
         - num is a valid string of 1–6 digits.
      Postcondition:
         - number = num.
    ------------------------------------------------------------------------*/

    void setDescription(const string& desc);
    /*------------------------------------------------------------------------
      Purpose:
         Updates the account description.
      Precondition:
         - desc is a valid string.
      Postcondition:
         - description = desc.
    ------------------------------------------------------------------------*/

    void setBalance(double bal);
    /*------------------------------------------------------------------------
      Purpose:
         Sets the account’s balance to a new value.
      Precondition:
         - bal is a valid number.
      Postcondition:
         - balance = bal.
    ------------------------------------------------------------------------*/


    //-- Transaction Operations ----------------------------------------------

    void applyTransaction(const Transaction& tr);
    /*------------------------------------------------------------------------
      Purpose:
         Updates the account balance according to a single transaction.
         For example:
            - Debit increases or decreases balance depending on account type
              (implementation-dependent).
            - Credit similarly affects balance.

      Precondition:
         - tr is a valid Transaction with amount and type.

      Postcondition:
         - balance modified based on tr.
         - No transaction is stored; only balance changes.
    ------------------------------------------------------------------------*/

    void addTransaction(const Transaction& tr);
    /*------------------------------------------------------------------------
      Purpose:
         Adds a transaction to the account and updates the balance.

      Precondition:
         - tr is a valid Transaction.

      Postcondition:
         - tr is appended to jvs.
         - balance is adjusted according to tr.
    ------------------------------------------------------------------------*/

    bool removeTransaction(size_t index, Transaction& removed);
    /*------------------------------------------------------------------------
      Purpose:
         Removes a transaction at the given index and returns it to caller.

      Precondition:
         - index < jvs.size()
         - removed is a reference that will store the deleted transaction.

      Postcondition:
         - If index is valid:
             * removed = jvs[index]
             * transaction is erased from vector
             * balance is adjusted in reverse (undo transaction)
             * returns true
         - If index invalid:
             * removed is unchanged
             * returns false
    ------------------------------------------------------------------------*/
};

#endif // ACCOUNT_H