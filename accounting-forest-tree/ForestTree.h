/*------------------------------------------------------------------------------
  File: ForestTree.h
  Authors: Mira Mheish, Maya Halabi, Reem El Hassan
  Project: Lebanese Financial Accounts System
  Description:
      Declares the ForestTree class which models the hierarchical Lebanese
      Chart of Accounts as a general tree (forest) with a dummy root. Each node
      holds an Account and pointers to its children and siblings.

  Responsibilities:
      - Manage structure of accounts.
      - Provide account insertion, deletion, searching.
      - Support transaction propagation through parent accounts.
      - Generate reports and export full chart.

  Last Modified: November 2025
------------------------------------------------------------------------------*/

#ifndef FORESTTREE_H
#define FORESTTREE_H

/* ForestTree.h ---------------------------------------------------------------
 
  This header file defines the ForestTree class, which implements a tree (or 
  forest) structure representing a chart of accounts. Each node in the tree 
  corresponds to an Account, and child nodes represent sub-accounts.

  Basic operations:
    - Constructor / Destructor:
        ForestTree();       // Creates an empty forest
        ~ForestTree();      // Frees all dynamically allocated memory

    - State check:
        bool isEmpty() const;
          * Checks whether the forest is empty.

    - File operations:
        void loadFromFile(const string& filename);
          * Builds the forest from a given file containing account data.

    - Account operations:
        bool addAccount(const string& number,
                        const string& description,
                        double balance = 0.0);
          * Adds a new account to the forest at the correct hierarchical position.

        bool removeAccount(const string& number);
          * Removes an account (and its entire subtree) from the forest.

        bool searchAndShow(const string& accNumber) const;
          * Searches for an account and, if found, displays its basic information.

    - Transaction operations:
        bool addTransactionToAccount(const string& accNumber,
                                     const Transaction& tr);
          * Adds a transaction to the specified account.

        bool removeTransactionFromAccount(const string& accNumber,
                                          size_t index);
          * Removes a transaction at a given index from the specified account.

        void printAccountTransactions(const string& accNumber) const;
          * Displays all transactions for a specific account.

    - Reporting:
        void printAccountReportToFile(const string& accNumber) const;
          * Generates a detailed report for a specific account and saves it to a file.

        void printForestToDatedFile() const;
          * Prints the entire forest (chart of accounts) to a dated report file.

-------------------------------------------------------------------------------*/

#include <string>
#include <fstream>
#include "Account.h"
using namespace std;

class ForestTree {
private:
    /*-----------------------------------------------------------------------
      Class: Node
      Purpose: Represents a single node in the forest structure. Each node
               holds an Account and pointers to its first child and next sibling.
      Data Members:
        - data:        The Account stored at this node.
        - firstChild:  Pointer to the first child node (sub-account).
        - nextSibling: Pointer to the next sibling node at the same level.
    -----------------------------------------------------------------------*/
    class Node {
    public:
        Account data;
        Node* firstChild;
        Node* nextSibling;

        /*-------------------------------------------------------------------
          Constructor: Node
          Purpose: Initializes a node with the given Account.
          Precondition: acc is a valid Account object.
          Postcondition:
            - data is set to acc,
            - firstChild and nextSibling are set to NULL.
        -------------------------------------------------------------------*/
        Node(const Account& acc)
            : data(acc), firstChild(NULL), nextSibling(NULL) {}
    };

    Node* root;  // Pointer to the root of the forest; may represent a dummy root or first top-level account.

    //-- Private Utility Functions

    void destroy(Node* node);
    /*-----------------------------------------------------------------------
      Purpose: Recursively deallocates all nodes in the subtree rooted at node.
      Precondition: node may be nullptr or point to a valid subtree.
      Postcondition: All nodes in the subtree are deleted and memory is freed.
    -----------------------------------------------------------------------*/

    Node* findNode(Node* node, const string& accNumber) const;
    /*-----------------------------------------------------------------------
      Purpose: Searches recursively for a node containing the given account 
               number, starting from the specified node.
      Precondition:
        - node is either nullptr or a valid pointer in the tree.
        - accNumber is the account number to search for.
      Postcondition:
        - Returns a pointer to the Node containing the account, if found;
          otherwise returns nullptr.
    -----------------------------------------------------------------------*/

    Node* insertAsChildSorted(Node* parent, const Account& acc);
    /*-----------------------------------------------------------------------
      Purpose: Inserts a new child node under the given parent node while
               maintaining a sorted order among siblings (e.g., by account 
               number).
      Precondition:
        - parent is a valid Node pointer (or nullptr if inserting at root level).
        - acc is a valid Account object.
      Postcondition:
        - A new node is created and inserted as one of parent's children
          (or at the top level, depending on implementation).
        - Returns a pointer to the newly inserted node.
    -----------------------------------------------------------------------*/

    bool removeNode(Node*& node, const string& accNumber);
    /*-----------------------------------------------------------------------
      Purpose: Removes the node identified by accNumber from the subtree 
               rooted at 'node'. This includes its entire subtree.
      Precondition:
        - node is a reference to a pointer to a valid subtree or nullptr.
        - accNumber is the account number to remove.
      Postcondition:
        - If the account is found, it and its descendants are removed and
          memory is freed. The parent's child/sibling links are updated.
        - Returns true if removal was successful, false otherwise.
    -----------------------------------------------------------------------*/

    bool removeNodeWithChildren(Node*& node, const string& accNumber);
    /*-----------------------------------------------------------------------
    Purpose: Removes the node with the given account number, including all
           of its children (full subtree deletion).

    Precondition:
      - node is a valid subtree pointer (or nullptr).
      - accNumber is a valid account number.

    Postcondition:
      - If found, the node and all its descendants are deleted and pointers
        are updated. Returns true.
      - If not found, tree is unchanged and returns false.
    -----------------------------------------------------------------------*/

    void printAccountSubtree(Node* node, ofstream& out, int level) const;
    /*-----------------------------------------------------------------------
      Purpose: Prints an account and its subtree (its sub-accounts) to the
               given output file stream with indentation representing levels.
      Precondition:
        - node is either nullptr or a valid Node pointer.
        - out is an open and valid ofstream object.
        - level indicates the current depth in the tree (used for indentation).
      Postcondition:
        - The subtree structure and account data are written to the file.
    -----------------------------------------------------------------------*/

    void printForest(Node* node, ofstream& out, int level) const;
    /*-----------------------------------------------------------------------
      Purpose: Recursively prints the entire forest (starting from 'node') 
               to the output stream with indentation based on the level.
      Precondition:
        - node is either nullptr or a valid Node pointer.
        - out is an open and valid ofstream object.
        - level indicates the current depth in the tree.
      Postcondition:
        - All accounts in the forest are printed in a hierarchical format.
    -----------------------------------------------------------------------*/

    string getTodayString() const;
    /*-----------------------------------------------------------------------
      Purpose: Returns a string representing today's date, typically used 
               for naming report files (e.g., "2025-11-24").
      Precondition: None.
      Postcondition:
        - A date string in an implementation-defined format is returned.
    -----------------------------------------------------------------------*/

public:
    //-- Constructors and Destructor

    ForestTree();
    /*-----------------------------------------------------------------------
      Purpose: Default constructor that initializes an empty forest.
      Precondition: None.
      Postcondition:
        - root is set to nullptr (empty forest).
    -----------------------------------------------------------------------*/

    ~ForestTree();
    /*-----------------------------------------------------------------------
      Purpose: Destructor that deallocates all dynamically allocated memory
               used by the forest.
      Precondition: None.
      Postcondition:
        - All nodes in the forest are deleted and memory is freed.
    -----------------------------------------------------------------------*/

    //-- State Check

    bool isEmpty() const;
    /*-----------------------------------------------------------------------
      Purpose: Checks whether the forest is empty.
      Precondition: None.
      Postcondition:
        - Returns true if the forest has no nodes; false otherwise.
    -----------------------------------------------------------------------*/

    //-- File Operations

    void loadFromFile(const string& filename);
    /*-----------------------------------------------------------------------
      Purpose: Loads accounts from a file and constructs the forest according
               to the account numbers and their hierarchical structure.
      Precondition:
        - filename refers to a valid file containing account data in the 
          expected format.
      Postcondition:
        - Existing forest content may be cleared (depending on implementation),
          and replaced by the structure defined in the file.
    -----------------------------------------------------------------------*/

    //-- Account Management

    bool addAccount(const string& number,
                    const string& description,
                    double balance = 0.0);
    /*-----------------------------------------------------------------------
      Purpose: Adds a new account with the specified number, description, 
               and initial balance to the forest in its correct hierarchical 
               position.
      Precondition:
        - number and description are valid strings.
        - balance is a valid double value (default is 0.0).
      Postcondition:
        - If insertion succeeds, a corresponding node is added to the forest.
        - Returns true if the account was successfully added; false otherwise
          (for example, if the parent account is missing or number is duplicate).
    -----------------------------------------------------------------------*/

    bool removeAccount(const string& number);
    /*-----------------------------------------------------------------------
      Purpose: Removes an account (identified by its number) and all its 
               sub-accounts from the forest.
      Precondition:
        - number is a valid account number.
      Postcondition:
        - If found, the account node and its entire subtree are removed and
          memory is freed.
        - Returns true if the account was successfully removed; false otherwise.
    -----------------------------------------------------------------------*/

    //-- Transaction Management

    bool addTransactionToAccount(const string& accNumber,
                                 const Transaction& tr);
    /*-----------------------------------------------------------------------
      Purpose: Adds a transaction to the account with the given account number.
      Precondition:
        - accNumber corresponds to an existing account in the forest.
        - tr is a valid Transaction object.
      Postcondition:
        - If the account is found, the transaction is added to its list of 
          transactions and the account balance may be updated accordingly.
        - Returns true if the transaction was successfully added; false otherwise.
    -----------------------------------------------------------------------*/

    bool removeTransactionFromAccount(const string& accNumber,
                                      size_t index);
    /*-----------------------------------------------------------------------
      Purpose: Removes a transaction at the specified index from the account
               with the given number.
      Precondition:
        - accNumber corresponds to an existing account in the forest.
        - index is a valid position within the account's transaction list.
      Postcondition:
        - If successful, the transaction is removed and the account balance 
          may be updated accordingly.
        - Returns true if the transaction was successfully removed; 
          false otherwise.
    -----------------------------------------------------------------------*/

    void printAccountTransactions(const string& accNumber) const;
    /*-----------------------------------------------------------------------
      Purpose: Displays all transactions associated with the specified account.
      Precondition:
        - accNumber corresponds to an existing account.
      Postcondition:
        - If the account is found, its transactions are printed to the console
          or standard output.
        - If not found, an appropriate message may be displayed (implementation-
          dependent).
    -----------------------------------------------------------------------*/

    //-- Reporting

    void printAccountReportToFile(const string& accNumber) const;
    /*-----------------------------------------------------------------------
      Purpose: Generates a detailed report for a specific account, including
               its balance and transactions, and writes it to a file.
      Precondition:
        - accNumber corresponds to an existing account.
      Postcondition:
        - A report file is created (typically named using the account number 
          and/or current date), and the account details are written to it.
    -----------------------------------------------------------------------*/

    bool searchAndShow(const string& accNumber) const;
    /*-----------------------------------------------------------------------
      Purpose: Searches for an account by its number and, if found, displays its
               information.
      Precondition:
        - accNumber is a valid account number.
      Postcondition:
        - Returns true if the account is found and shown; false otherwise.
    -----------------------------------------------------------------------*/

    void printForestToDatedFile() const;
    /*-----------------------------------------------------------------------
      Purpose: Prints the entire forest (chart of accounts) to a file whose 
               name includes today's date.
      Precondition: None.
      Postcondition:
        - A file is created and the full hierarchical structure of accounts 
          is written to it using indentation to reflect levels.
    -----------------------------------------------------------------------*/
};

#endif // FORESTTREE_H