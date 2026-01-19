/*------------------------------------------------------------------------------
  File: Transaction.h
  Authors: Mira Mheish, Reem El Hassan, Maya Halabi
  Project: Lebanese Financial Accounts System
  Description:
      Defines the Transaction class, which represents a single accounting
      entry (Debit or Credit) applied to an account. Each transaction stores
      an amount, a type ('D' for debit, 'C' for credit), and a descriptive note.

  Responsibilities:
      - Hold transaction data.
      - Provide accessors and mutators.
      - Support stream input and output for user interaction.

  Last Modified: November 2025
------------------------------------------------------------------------------*/

#ifndef TRANSACTION_H
#define TRANSACTION_H

/* Transaction.h ---------------------------------------------------------------
   
   This header file defines the Transaction class, which represents a single
   debit or credit entry posted to an Account. A Transaction contains:
      - A monetary amount,
      - A type ('D' for debit or 'C' for credit),
      - A small descriptive note.

   Basic operations:
      - Create and modify a transaction,
      - Access individual fields,
      - Read/Write transactions from/to input/output streams.

-------------------------------------------------------------------------------*/

#include <iostream>
#include <string>
using namespace std;

class Transaction {
private:
    double amount;   // Monetary amount for this transaction
    char type;       // 'D' = debit, 'C' = credit
    string note;     // Short description or comment

public:

    //-- Constructors ---------------------------------------------------------

    Transaction();
    /*------------------------------------------------------------------------
      Purpose:
         Default constructor that builds an empty Transaction with:
           - amount = 0.0,
           - type   = 'D' (default),
           - note   = "" (empty).

      Precondition:  None.
      Postcondition:
         - Transaction object initialized to default values.
    ------------------------------------------------------------------------*/

    Transaction(double amt, char t, const string& n);
    /*------------------------------------------------------------------------
      Purpose:
         Constructs a Transaction with the given amount, type, and note.

      Precondition:
         - amt is a valid numeric amount.
         - t must be 'D' or 'C'.
         - n is a valid descriptive string.

      Postcondition:
         - amount = amt
         - type   = t
         - note   = n
    ------------------------------------------------------------------------*/


    //-- Accessors ------------------------------------------------------------

    double getAmount() const;
    /*------------------------------------------------------------------------
      Purpose: Returns the amount of the transaction.
      Precondition:  None.
      Postcondition: Returns amount.
    ------------------------------------------------------------------------*/

    char getType() const;
    /*------------------------------------------------------------------------
      Purpose: Returns the transaction type ('D' or 'C').
      Precondition:  None.
      Postcondition: Returns type.
    ------------------------------------------------------------------------*/

    const string& getNote() const;
    /*------------------------------------------------------------------------
      Purpose: Returns the descriptive note of the transaction.
      Precondition: None.
      Postcondition: Returns reference to note.
    ------------------------------------------------------------------------*/


    //-- Mutators -------------------------------------------------------------

    void setAmount(double amt);
    /*------------------------------------------------------------------------
      Purpose: Sets the transaction amount.
      Precondition: amt is a valid double.
      Postcondition: amount = amt.
    ------------------------------------------------------------------------*/

    void setType(char t);
    /*------------------------------------------------------------------------
      Purpose: Sets the transaction type.
      Precondition:
         - t must be 'D' or 'C'.
      Postcondition:
         - type = t.
    ------------------------------------------------------------------------*/

    void setNote(const string& n);
    /*------------------------------------------------------------------------
      Purpose: Sets the description/note for the transaction.
      Precondition: n is a valid string.
      Postcondition: note = n.
    ------------------------------------------------------------------------*/


    //-- Stream Operators -----------------------------------------------------

    friend istream& operator>>(istream& in, Transaction& tr);
    /*------------------------------------------------------------------------
      Purpose:
         Reads a transaction from an input stream.
         Expected format (example):
             150.75 D Maintenance fee
         i.e., amount, type, and the rest of the line as note.

      Precondition:
         - in is a valid input stream.
      Postcondition:
         - tr.amount, tr.type, and tr.note are updated based on the input.
         - Returns reference to in.
    ------------------------------------------------------------------------*/

    friend ostream& operator<<(ostream& out, const Transaction& tr);
    /*------------------------------------------------------------------------
      Purpose:
         Writes a formatted representation of the transaction to an output
         stream. Example output:
             [D] 150.75  -  Maintenance fee

      Precondition:
         - out is a valid output stream.
      Postcondition:
         - Transaction fields are written to out.
         - Returns reference to out.
    ------------------------------------------------------------------------*/
};

#endif // TRANSACTION_H