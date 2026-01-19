/*------------------------------------------------------------------------------
  File: ForestTree.cpp
  Authors: Reem El Hassan, Mira Mheish, Maya Halabi
  Project: Lebanese Financial Accounts System
  Description:
      Implements the ForestTree class including all recursive tree operations:
      - node insertion and deletion,
      - search,
      - transaction propagation,
      - loading from file,
      - generating reports,
      - exporting the full chart.

  Notes:
      - Uses a dummy root to simplify management of top-level accounts.
      - Removal supports optional full subtree deletion.
      - Many functions are recursive for efficient tree traversal.

  Last Modified: November 2025
------------------------------------------------------------------------------*/

#include "ForestTree.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <ctime>

using namespace std;

// ---------- Private Helpers ----------

/*-----------------------------------------------------------------------
  Purpose: Recursively delete all nodes in the subtree rooted at node.
  Precondition: node is either nullptr or a valid pointer.
  Postcondition: All nodes in that subtree are deleted.
-----------------------------------------------------------------------*/
void ForestTree::destroy(Node* node) {
    if (!node) return;
    destroy(node->firstChild);
    destroy(node->nextSibling);
    delete node;
}

/*-----------------------------------------------------------------------
  Purpose: Find and return the node with the given account number.
  Precondition: node is root or any subtree root.
  Postcondition: Returns pointer to node if found, nullptr otherwise.
-----------------------------------------------------------------------*/
ForestTree::Node* ForestTree::findNode(Node* node, const string& accNumber) const {
    if (!node) return nullptr;

    if (node->data.getNumber() == accNumber) {
        return node;
    }

    Node* found = findNode(node->firstChild, accNumber);
    if (found) return found;

    return findNode(node->nextSibling, accNumber);
}

/*-----------------------------------------------------------------------
  Purpose: Insert a new account as a child of parent in sorted order.
  Precondition: parent is not nullptr.
  Postcondition: New node is created, inserted among parent's children,
                 and its pointer is returned.
-----------------------------------------------------------------------*/
ForestTree::Node* ForestTree::insertAsChildSorted(Node* parent, const Account& acc) {
    if (!parent) return nullptr;

    Node* newNode = new Node(acc);
    Node*& first = parent->firstChild;

    // Insert at beginning or into sorted position
    if (!first || first->data.getNumber() > acc.getNumber()) {
        newNode->nextSibling = first;
        first = newNode;
        return newNode;
    }

    Node* current = first;
    while (current->nextSibling &&
           current->nextSibling->data.getNumber() < acc.getNumber()) {
        current = current->nextSibling;
    }

    newNode->nextSibling = current->nextSibling;
    current->nextSibling = newNode;

    return newNode;
}

/*-----------------------------------------------------------------------
  Purpose: Remove a node by account number, only if it has no children.
  Precondition: node is a reference to a valid subtree pointer.
  Postcondition:
     - If node found and has no children, it is deleted and function
       returns true.
     - If node has children, nothing is removed and false is returned.
-----------------------------------------------------------------------*/
bool ForestTree::removeNode(Node*& node, const string& accNumber) {
    if (!node) return false;

    if (node->data.getNumber() == accNumber) {
        if (node->firstChild != nullptr) {
            cout << "Cannot remove account " << accNumber
                 << " because it has subaccounts.\n";
            return false;
        }
        Node* temp = node;
        node = node->nextSibling;
        delete temp;
        return true;
    }

    if (removeNode(node->firstChild, accNumber)) return true;

    return removeNode(node->nextSibling, accNumber);
}

/*-----------------------------------------------------------------------
  Purpose: Print an account and all its subtree (including transactions)
           into the given output file with indentation.
  Precondition: node is a valid node or nullptr; out is open.
  Postcondition: Full subtree of node is written to the stream.
-----------------------------------------------------------------------*/
void ForestTree::printAccountSubtree(Node* node, ofstream& out, int level) const {
    if (!node) return;

    for (int i = 0; i < level; ++i) {
        out << "  ";
    }

    out << node->data.getNumber() << " - "
        << node->data.getDescription()
        << " | Balance: " << node->data.getBalance() << "\n";

    const vector<Transaction>& txs = node->data.getTransactions();
    for (size_t i = 0; i < txs.size(); ++i) {
        for (int j = 0; j < level + 1; ++j) {
            out << "  ";
        }
        out << "JV #" << i << " -> " << txs[i] << "\n";
    }

    printAccountSubtree(node->firstChild, out, level + 1);
    printAccountSubtree(node->nextSibling, out, level);
}

/*-----------------------------------------------------------------------
  Purpose: Print the forest structure (accounts only) starting at node.
  Precondition: node is a valid node or nullptr; out is open.
  Postcondition: All nodes in subtree are printed hierarchically.
-----------------------------------------------------------------------*/
void ForestTree::printForest(Node* node, ofstream& out, int level) const {
    if (!node) return;

    for (int i = 0; i < level; ++i) {
        out << "  ";
    }

    out << node->data.getNumber() << " - "
        << node->data.getDescription()
        << " | Balance: " << node->data.getBalance() << "\n";

    printForest(node->firstChild, out, level + 1);
    printForest(node->nextSibling, out, level);
}

/*-----------------------------------------------------------------------
  Purpose: Get today's date as a compact string (YYYYMMDD).
  Precondition: None.
  Postcondition: Returned string contains formatted date.
-----------------------------------------------------------------------*/
string ForestTree::getTodayString() const {
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    ostringstream oss;
    oss << (now->tm_year + 1900)
        << setw(2) << setfill('0') << (now->tm_mon + 1)
        << setw(2) << setfill('0') << now->tm_mday;
    return oss.str();
}

// ---------- Public Methods ----------

/*-----------------------------------------------------------------------
  Purpose: Construct a ForestTree with a dummy ROOT account node.
  Precondition: None.
  Postcondition: root is allocated and points to the dummy root node.
-----------------------------------------------------------------------*/
ForestTree::ForestTree() {
    Account rootAcc("", "ROOT", 0.0);
    root = new Node(rootAcc);
}

/*-----------------------------------------------------------------------
  Purpose: Destroy the ForestTree and free all allocated memory.
  Precondition: None.
  Postcondition: All nodes including root are deleted.
-----------------------------------------------------------------------*/
ForestTree::~ForestTree() {
    destroy(root);
}

/*-----------------------------------------------------------------------
  Purpose: Check if the forest has any real accounts.
  Precondition: None.
  Postcondition: Returns true if no children under dummy root, else false.
-----------------------------------------------------------------------*/
bool ForestTree::isEmpty() const {
    return root == nullptr || root->firstChild == nullptr;
}

/*-----------------------------------------------------------------------
  Purpose: Load accounts and balances from a text file into the tree.
  Precondition: filename refers to an existing readable file.
  Postcondition:
      - Existing accounts are cleared.
      - New accounts are added and organized hierarchically.
-----------------------------------------------------------------------*/
void ForestTree::loadFromFile(const string& filename) {
    if (!root) return;

    ifstream in(filename);
    if (!in) {
        cout << "Could not open accounts file: " << filename << "\n";
        return;
    }

    // Clear existing accounts
    destroy(root->firstChild);
    root->firstChild = nullptr;

    string line;

    while (getline(in, line)) {

        if (line.empty()) continue;

        // Skip lines that do not start with a digit
        if (!isdigit(line[0])) continue;

        size_t lastSpace = line.find_last_of(' ');
        if (lastSpace == string::npos) continue;

        string balStr = line.substr(lastSpace + 1);
        double bal = 0.0;
        try { bal = stod(balStr); } catch (...) { bal = 0.0; }

        string rest = line.substr(0, lastSpace);
        istringstream iss(rest);

        string number;
        iss >> number;
        if (number.empty()) continue;

        // Skip if account number contains any non-digit
        bool numeric = true;
        for (char c : number) {
            if (!isdigit(c)) {
                numeric = false;
                break;
            }
        }
        if (!numeric) continue;

        string desc;
        getline(iss, desc);
        if (!desc.empty() && desc[0] == ' ') {
            desc.erase(0, 1);
        }

        addAccount(number, desc, bal);
    }

    cout << "Accounts loaded from file: " << filename << "\n";
}

/*-----------------------------------------------------------------------
  Purpose: Add a new account if it does not already exist.
  Precondition: number is not empty; description is valid text.
  Postcondition:
      - If parent exists (or top level), account is inserted and true
        is returned; otherwise false.
-----------------------------------------------------------------------*/
bool ForestTree::addAccount(const string& number,
                            const string& description,
                            double balance)
{
    if (number.empty()) {
        cout << "Account number cannot be empty.\n";
        return false;
    }

    // --- Check if account already exists ---
    if (findNode(root->firstChild, number) != nullptr) {
        cout << "Account " << number << " already exists.\n";
        return false;
    }

    // --- Top-level accounts (one-digit) ---
    if (number.size() == 1) {
        Account acc(number, description, balance);
        insertAsChildSorted(root, acc);
        return true;
    }

    // --- Strict immediate-parent rule ---
    // Example: number = "1011" → parent must be "101"
    string parentNumber = number.substr(0, number.size() - 1);

    Node* parent = findNode(root->firstChild, parentNumber);
    if (!parent) {
        cout << "Cannot create account " << number
             << " because immediate parent account " << parentNumber
             << " does not exist.\n";
        return false;
    }

    // --- Parent exists → safe to insert ---
    Account acc(number, description, balance);
    insertAsChildSorted(parent, acc);

    return true;
}


/*-----------------------------------------------------------------------
  Purpose: Remove an account by number, optionally including its subtree.
  Precondition: number is not empty; tree is initialized.
  Postcondition:
      - If account not found → false.
      - If account has children → user is asked whether to delete subtree.
      - If user agrees or no children → account is removed and true returned.
-----------------------------------------------------------------------*/
bool ForestTree::removeAccount(const string& number) {
    if (number.empty()) return false;
    if (!root) return false;

    // Find the node
    Node* node = findNode(root->firstChild, number);
    if (!node) {
        cout << "Account " << number << " not found.\n";
        return false;
    }

    // If it has children → ask user
    if (node->firstChild != nullptr) {
        string ans;
        cout << "Account " << number << " has subaccounts. Delete them as well? (yes/no): ";
        getline(cin, ans);

        if (ans != "yes" && ans != "YES" && ans != "Yes") {
            cout << "Deletion cancelled.\n";
            return false;
        }

        // FORCE delete: entire subtree
        return removeNodeWithChildren(root->firstChild, number);
    }

    // No children → delete normally
    return removeNode(root->firstChild, number);
}

/*-----------------------------------------------------------------------
  Purpose: Remove a node and its entire subtree, including children.
  Precondition: node is a reference to a valid subtree pointer.
  Postcondition:
      - If account found, its subtree is destroyed and true is returned.
      - If not found, tree unchanged and false is returned.
-----------------------------------------------------------------------*/
bool ForestTree::removeNodeWithChildren(Node*& node, const string& accNumber) {
    if (!node) return false;

    if (node->data.getNumber() == accNumber) {
        // delete ENTIRE subtree
        destroy(node->firstChild);
        node->firstChild = nullptr;

        Node* temp = node;
        node = node->nextSibling;
        delete temp;
        return true;
    }

    if (removeNodeWithChildren(node->firstChild, accNumber)) return true;

    return removeNodeWithChildren(node->nextSibling, accNumber);
}

/*-----------------------------------------------------------------------
  Purpose: Add a transaction to the given account and update all parents.
  Precondition: accNumber exists; tr is a valid Transaction.
  Postcondition:
      - Transaction is added to main account.
      - All prefix accounts have their balance updated.
-----------------------------------------------------------------------*/
bool ForestTree::addTransactionToAccount(const string& accNumber,
                                         const Transaction& tr) {
    if (accNumber.empty()) {
        cout << "Account number cannot be empty.\n";
        return false;
    }

    Node* node = findNode(root->firstChild, accNumber);
    if (!node) {
        cout << "Account " << accNumber << " not found.\n";
        return false;
    }

    // Add to main account
    node->data.addTransaction(tr);

    // Update parents (all prefixes)
    for (int len = (int)accNumber.size() - 1; len >= 1; --len) {
        string prefix = accNumber.substr(0, len);
        Node* parent = findNode(root->firstChild, prefix);
        if (parent && parent != node) {
            parent->data.applyTransaction(tr);
        }
    }

    return true;
}

/*-----------------------------------------------------------------------
  Purpose: Remove a transaction by index and update account and parents
           by applying a reverse transaction.
  Precondition: accNumber exists; index is in range.
  Postcondition:
      - If successful, transaction is removed and balances adjusted.
      - Returns true on success, false on failure.
-----------------------------------------------------------------------*/
bool ForestTree::removeTransactionFromAccount(const string& accNumber,
                                              size_t index) {
    if (accNumber.empty()) return false;

    Node* node = findNode(root->firstChild, accNumber);
    if (!node) {
        cout << "Account " << accNumber << " not found.\n";
        return false;
    }

    Transaction removed;
    if (!node->data.removeTransaction(index, removed)) {
        cout << "No transaction at index " << index << " for account "
             << accNumber << ".\n";
        return false;
    }

    // Build a reverse transaction to cancel its effect
    char reverseType;
    if (removed.getType() == 'D' || removed.getType() == 'd') {
        reverseType = 'C';
    } else {
        reverseType = 'D';
    }
    Transaction inv(removed.getAmount(), reverseType, "Reversal of removed JV");

    // Apply reverse on same account
    node->data.applyTransaction(inv);

    // Apply reverse on all parents (prefix accounts)
    for (int len = (int)accNumber.size() - 1; len >= 1; --len) {
        string prefix = accNumber.substr(0, len);
        Node* parent = findNode(root->firstChild, prefix);
        if (parent && parent != node) {
            parent->data.applyTransaction(inv);
        }
    }

    return true;
}

/*-----------------------------------------------------------------------
  Purpose: Print all transactions of a specific account to the console.
  Precondition: accNumber exists in the tree.
  Postcondition:
      - If found, all transactions are listed with indices.
      - If not found, an error message is shown.
-----------------------------------------------------------------------*/
void ForestTree::printAccountTransactions(const string& accNumber) const {
    Node* node = findNode(root->firstChild, accNumber);
    if (!node) {
        cout << "Account " << accNumber << " not found.\n";
        return;
    }

    const vector<Transaction>& txs = node->data.getTransactions();
    if (txs.empty()) {
        cout << "No transactions for account " << accNumber << ".\n";
        return;
    }

    cout << "Transactions for account " << accNumber << ":\n";
    for (size_t i = 0; i < txs.size(); ++i) {
        cout << "  [" << i << "] " << txs[i] << "\n";
    }
}

/*-----------------------------------------------------------------------
  Purpose: Print a detailed report for an account and its subtree to a file.
  Precondition: accNumber exists.
  Postcondition:
      - A text file is created with account and subtree details.
-----------------------------------------------------------------------*/
void ForestTree::printAccountReportToFile(const string& accNumber) const {
    Node* node = findNode(root->firstChild, accNumber);
    if (!node) {
        cout << "Account " << accNumber << " not found.\n";
        return;
    }

    string desc = node->data.getDescription();
    string shortDesc = desc.substr(0, desc.size() > 10 ? 10 : desc.size());

    // Replace spaces in description part to avoid weird filenames
    for (size_t i = 0; i < shortDesc.size(); ++i) {
        if (shortDesc[i] == ' ') shortDesc[i] = '_';
    }

    string filename = accNumber + "_" + shortDesc + ".txt";
    ofstream out(filename);
    if (!out) {
        cout << "Could not open file " << filename << " for writing.\n";
        return;
    }

    out << "Detailed report for account " << accNumber << " - "
        << node->data.getDescription() << "\n\n";

    printAccountSubtree(node, out, 0);

    out.close();
    cout << "Report written to file: " << filename << "\n";
}

/*-----------------------------------------------------------------------
  Purpose: Search for an account and print its basic information.
  Precondition: None (accNumber may or may not exist).
  Postcondition:
      - If found, info is printed and true returned.
      - If not, message printed and false returned.
-----------------------------------------------------------------------*/
bool ForestTree::searchAndShow(const string& accNumber) const {
    Node* node = findNode(root->firstChild, accNumber);
    if (!node) {
        cout << "Account " << accNumber << " not found.\n";
        return false;
    }

    cout << "Account found:\n";
    cout << "Number: " << node->data.getNumber() << "\n";
    cout << "Description: " << node->data.getDescription() << "\n";
    cout << "Balance: " << node->data.getBalance() << "\n";

    const vector<Transaction>& txs = node->data.getTransactions();
    cout << "Number of transactions: " << txs.size() << "\n";
    return true;
}

/*-----------------------------------------------------------------------
  Purpose: Print the entire forest (all accounts) to a dated text file.
  Precondition: Forest is initialized; may be empty.
  Postcondition:
      - If non-empty, file "accountswithspace_YYYY-MM-DD.txt" is created and filled.
      - If empty, a message is printed and no file is written.
-----------------------------------------------------------------------*/
void ForestTree::printForestToDatedFile() const {
    if (!root || !root->firstChild) {
        cout << "Forest is empty, nothing to print.\n";
        return;
    }

    string dateStr = getTodayString();
    
    if (dateStr.size() == 8) {
        dateStr.insert(4, "-");
        dateStr.insert(7, "-");
    }
    
    string filename = "accountswithspace_" + dateStr + ".txt";

    ofstream out(filename);
    if (!out) {
        cout << "Could not open file " << filename << " for writing.\n";
        return;
    }

    out << "Complete chart of accounts - generated on " << dateStr << "\n\n";
    printForest(root->firstChild, out, 0);

    out.close();
    cout << "Forest printed to file: " << filename << "\n";
}