/*------------------------------------------------------------------------------
  File: Account.cpp
  Authors: Maya Halabi, Reem El Hassan, Mira Mheish
  Project: Lebanese Financial Accounts System
  Description:
      Implements methods of the Account class including balance management,
      transaction operations, accessors, and mutators.

  Notes:
      - Balance updates follow debit/credit rules.
      - Removing a transaction returns it to caller (used for reversals).

  Last Modified: November 2025
------------------------------------------------------------------------------*/

#include "Account.h"

/*------------------------------------------------------------------------------
  Constructor: Account
  Purpose:
      Default constructor that initializes an empty account with:
        - empty account number,
        - empty description,
        - balance = 0.0,
        - no transactions.

  Precondition:  None.
  Postcondition:
      - number      = ""
      - description = ""
      - balance     = 0.0
      - jvs is empty
------------------------------------------------------------------------------*/
Account::Account() : number(""), description(""), balance(0.0) {}


/*------------------------------------------------------------------------------
  Constructor: Account(const string& num, const string& desc, double bal)
  Purpose:
      Constructs an Account with a specific number, description, and balance.

  Precondition:
      - num is a valid account number string (1–6 digits expected).
      - desc is a valid text description.
      - bal is a valid double value.

  Postcondition:
      - number      = num
      - description = desc
      - balance     = bal
      - jvs remains empty
------------------------------------------------------------------------------*/
Account::Account(const string& num, const string& desc, double bal)
    : number(num), description(desc), balance(bal) {}


/*------------------------------------------------------------------------------
  Function: getNumber
  Purpose:
      Returns the account number.

  Precondition:  None.
  Postcondition:
      - Returns a constant reference to number.
------------------------------------------------------------------------------*/
const string& Account::getNumber() const {
    return number;
}


/*------------------------------------------------------------------------------
  Function: getDescription
  Purpose:
      Returns the account description.

  Precondition:  None.
  Postcondition:
      - Returns a constant reference to description.
------------------------------------------------------------------------------*/
const string& Account::getDescription() const {
    return description;
}


/*------------------------------------------------------------------------------
  Function: getBalance
  Purpose:
      Returns the current account balance.

  Precondition:  None.
  Postcondition:
      - Returns balance.
------------------------------------------------------------------------------*/
double Account::getBalance() const {
    return balance;
}


/*------------------------------------------------------------------------------
  Function: getTransactions
  Purpose:
      Returns a read-only reference to the vector of transactions.

  Precondition:  None.
  Postcondition:
      - Returns const reference to jvs.
------------------------------------------------------------------------------*/
const vector<Transaction>& Account::getTransactions() const {
    return jvs;
}


/*------------------------------------------------------------------------------
  Function: setNumber
  Purpose:
      Assigns a new account number.

  Precondition:
      - num must be a valid string.
  Postcondition:
      - number = num.
------------------------------------------------------------------------------*/
void Account::setNumber(const string& num) {
    number = num;
}


/*------------------------------------------------------------------------------
  Function: setDescription
  Purpose:
      Assigns a new description to the account.

  Precondition:
      - desc is a valid string.
  Postcondition:
      - description = desc.
------------------------------------------------------------------------------*/
void Account::setDescription(const string& desc) {
    description = desc;
}


/*------------------------------------------------------------------------------
  Function: setBalance
  Purpose:
      Sets the account's balance to a new value.

  Precondition:
      - bal is a valid double.
  Postcondition:
      - balance = bal.
------------------------------------------------------------------------------*/
void Account::setBalance(double bal) {
    balance = bal;
}


/*------------------------------------------------------------------------------
  Function: applyTransaction
  Purpose:
      Adjusts the account's balance based on a single transaction.
        - Debit ('D')  increases balance.
        - Credit ('C') decreases balance.

  Precondition:
      - tr is a valid Transaction.
      - tr.type is 'D', 'd', 'C', or 'c'.

  Postcondition:
      - balance updated accordingly.
------------------------------------------------------------------------------*/
void Account::applyTransaction(const Transaction& tr) {
    if (tr.getType() == 'D' || tr.getType() == 'd') {
        balance += tr.getAmount();
    } else if (tr.getType() == 'C' || tr.getType() == 'c') {
        balance -= tr.getAmount();
    }
}


/*------------------------------------------------------------------------------
  Function: addTransaction
  Purpose:
      Adds a Transaction to the account and updates the running balance.

  Precondition:
      - tr is a valid Transaction.

  Postcondition:
      - tr is appended to jvs.
      - balance is updated using applyTransaction(tr).
------------------------------------------------------------------------------*/
void Account::addTransaction(const Transaction& tr) {
    jvs.push_back(tr);
    applyTransaction(tr);
}


/*------------------------------------------------------------------------------
  Function: removeTransaction
  Purpose:
      Removes a transaction at the given index and returns it to caller.

  Precondition:
      - index < jvs.size()
      - removed is a reference that will receive the erased transaction.

  Postcondition:
      - If index valid:
          * removed = jvs[index]
          * jvs[index] erased from vector
          * balance is NOT automatically recalculated here
          * returns true
      - If index invalid:
          * removed unchanged
          * returns false
------------------------------------------------------------------------------*/
bool Account::removeTransaction(size_t index, Transaction& removed) {
    if (index >= jvs.size()) {
        return false;
    }
    removed = jvs[index];
    jvs.erase(jvs.begin() + index);
    return true;
}