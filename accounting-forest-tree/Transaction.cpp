/*------------------------------------------------------------------------------
  File: Transaction.cpp
  Authors: Reem El Hassan, Mira Mheish, Maya Halabi
  Project: Lebanese Financial Accounts System
  Description:
      Implements all functions of the Transaction class including constructors,
      getters, setters, and stream operators for reading/writing transaction data.

  Notes:
      - Reading uses interactive prompts (amount, type, note).
      - Output format is friendly and clear for reporting.

  Last Modified: November 2025
------------------------------------------------------------------------------*/

#include "Transaction.h"

/*------------------------------------------------------------------------------
  Constructor: Transaction
  Purpose:
      Default constructor that initializes a Transaction with zero amount,
      type 'D' (debit), and an empty note.

  Precondition:  None.
  Postcondition:
      - amount = 0.0
      - type   = 'D'
      - note   = ""
------------------------------------------------------------------------------*/
Transaction::Transaction() : amount(0.0), type('D'), note("") {}


/*------------------------------------------------------------------------------
  Constructor: Transaction(double amt, char t, const string& n)
  Purpose:
      Constructs a Transaction object with a specific amount, type, and note.

  Precondition:
      - amt is a valid numeric value.
      - t must be either 'D' or 'C' (upper/lowercase allowed).
      - n is a valid descriptive string.

  Postcondition:
      - amount = amt
      - type   = t
      - note   = n
------------------------------------------------------------------------------*/
Transaction::Transaction(double amt, char t, const string& n)
    : amount(amt), type(t), note(n) {}


/*------------------------------------------------------------------------------
  Function: getAmount
  Purpose:
      Returns the transaction amount.

  Precondition:  None.
  Postcondition:
      - Returns amount.
------------------------------------------------------------------------------*/
double Transaction::getAmount() const {
    return amount;
}


/*------------------------------------------------------------------------------
  Function: getType
  Purpose:
      Returns the type of the transaction ('D' for debit or 'C' for credit).

  Precondition:  None.
  Postcondition:
      - Returns type.
------------------------------------------------------------------------------*/
char Transaction::getType() const {
    return type;
}


/*------------------------------------------------------------------------------
  Function: getNote
  Purpose:
      Returns the descriptive note associated with the transaction.

  Precondition:  None.
  Postcondition:
      - Returns reference to note.
------------------------------------------------------------------------------*/
const string& Transaction::getNote() const {
    return note;
}


/*------------------------------------------------------------------------------
  Function: setAmount
  Purpose:
      Updates the monetary amount of the transaction.

  Precondition:
      - amt is a valid double.
  Postcondition:
      - amount = amt.
------------------------------------------------------------------------------*/
void Transaction::setAmount(double amt) {
    amount = amt;
}


/*------------------------------------------------------------------------------
  Function: setType
  Purpose:
      Updates the transaction type.

  Precondition:
      - t must be 'D' or 'C'.
  Postcondition:
      - type = t.
------------------------------------------------------------------------------*/
void Transaction::setType(char t) {
    type = t;
}


/*------------------------------------------------------------------------------
  Function: setNote
  Purpose:
      Updates the description associated with the transaction.

  Precondition:
      - n is a valid string.
  Postcondition:
      - note = n.
------------------------------------------------------------------------------*/
void Transaction::setNote(const string& n) {
    note = n;
}


/*------------------------------------------------------------------------------
  Operator: operator>> (istream& in, Transaction& tr)
  Purpose:
      Reads a transaction from an input stream. Prompts the user for:
         - Amount
         - Type (D/C)
         - Note (full line)

  Expected input format (interactive):
      Enter amount: 150
      Enter type (D for debit, C for credit): D
      Enter a small note for this transaction: Maintenance fee

  Precondition:
      - in is a valid input stream.
  Postcondition:
      - tr.amount, tr.type, and tr.note are updated based on user input.
      - Returns reference to input stream.
------------------------------------------------------------------------------*/
istream& operator>>(istream& in, Transaction& tr) {
    double amt;
    char t;
    string dummy;
    string n;

    cout << "Enter amount: ";
    in >> amt;

    cout << "Enter type (D for debit, C for credit): ";
    in >> t;

    getline(in, dummy); // clear leftover newline
    cout << "Enter a small note for this transaction: ";
    getline(in, n);

    tr.amount = amt;
    tr.type = t;
    tr.note = n;

    return in;
}


/*------------------------------------------------------------------------------
  Operator: operator<< (ostream& out, const Transaction& tr)
  Purpose:
      Outputs a formatted representation of a transaction. For example:
          Amount: 150, Type: Debit, Note: Maintenance fee

  Precondition:
      - out is a valid output stream.
  Postcondition:
      - Transaction information is written to the output stream.
      - Returns reference to output stream.
------------------------------------------------------------------------------*/
ostream& operator<<(ostream& out, const Transaction& tr) {
    out << "Amount: " << tr.amount
        << ", Type: "
        << ((tr.type == 'D' || tr.type == 'd') ? "Debit" : "Credit")
        << ", Note: " << tr.note;
    return out;
}