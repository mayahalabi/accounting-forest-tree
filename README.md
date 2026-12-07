# Lebanese Financial Accounts System – Forest Tree

A C++ console application for managing a hierarchical chart of accounts, recording debit and credit transactions, propagating balance changes through parent accounts, and generating financial reports. The project models account relationships using a custom general-tree structure rather than a flat collection of accounts.

## Features

- Load account numbers, descriptions and opening balances from a text file.
- Create accounts with duplicate detection and immediate-parent checks.
- Maintain siblings in sorted account-number order.
- Delete leaf accounts or, with confirmation, entire account subtrees.
- Search recursively for an account and display its balance and transaction count.
- Record debit and credit transactions with descriptive notes.
- Propagate transaction effects to ancestor accounts using account-number prefixes.
- Remove transactions by index and reverse their balance effects.
- List account transactions and generate detailed text reports.
- Export the full chart of accounts to a date-stamped file.

## Technologies and concepts

C++ (C++11 or later), object-oriented programming, recursive depth-first traversal, first-child/next-sibling trees, dynamic allocation, `std::vector`, stream operator overloading, file streams, string parsing and exception handling.

## Architecture

| Component | Responsibility |
| --- | --- |
| `Transaction` | Stores amount, debit/credit type and note; supports stream input and output. |
| `Account` | Stores account number, description, running balance and a vector of transactions. |
| `ForestTree` | Owns the dummy root and linked tree nodes; handles insertion, searching, deletion, balance propagation and reports. |
| `main.cpp` | Provides the interactive nine-option console menu. |

```mermaid
flowchart TD
    CLI[Console interface] --> F[ForestTree]
    F --> R[Dummy root]
    R --> A[1 - Equity and liabilities]
    R --> B[2 - Fixed assets]
    R --> C[9 - Internal management accounts]
    C --> D[91 - Internal cost centers]
    D --> E[911 - Production cost center]
    E --> G[9111 - Labor cost allocation]
    F --> Reports[Text reports]
```

The diagram shows selected logical parent-child relationships, not every node or the physical pointer layout. Each node owns an `Account` value and has two pointers: `firstChild` and `nextSibling`. A dummy root connects the top-level account trees. Recursive destruction releases the allocated nodes.

## Transaction processing

The application uses a signed-balance convention: debit adds the amount and credit subtracts it. For a debit of 200 posted to `9111`, the account and its existing ancestors `911`, `91` and `9` each receive a +200 adjustment. The transaction record is stored only on `9111`. Removing the transaction applies the opposite adjustment to the same account and its ancestors; the reversal is not retained as a separate audit entry.

Initial balances are loaded as supplied; they are not automatically recomputed from descendants. This is a demonstration of hierarchical balance propagation, not a complete double-entry accounting engine.

## Project structure

```text
accounting-forest-tree/
├── Account.cpp
├── Account.h
├── ForestTree.cpp
├── ForestTree.h
├── Transaction.cpp
├── Transaction.h
├── main.cpp
├── Makefile
├── 1_EQUITY_AND.txt
├── 9_INTERNAL_M.txt
├── accountswithspace_2025-11-25.txt
└── README.md
```

The three report files are supplied examples of generated output. The original input file `accountswithspace.txt` is expected by the program but was not included in the reviewed materials. NetBeans build metadata may also exist in the repository; the supplied Makefile refers to files under `nbproject/`.

## Getting started

Use a C++ compiler such as GCC or Clang. From the repository directory, compile the source files directly:

```bash
g++ -std=c++11 main.cpp Account.cpp Transaction.cpp ForestTree.cpp -o accounting_system
```

The current `main.cpp` uses a machine-specific absolute Windows input path. Before running on another computer, change only the input-path assignment to:

```cpp
string accountsFile = "accountswithspace.txt";
```

Place the input file in the working directory. The following is an illustrative minimal input (not the original dataset):

```text
1 EQUITY AND LIABILITIES 0
10 Capital and reserves 0
101 Capital 0
9 INTERNAL MANAGEMENT ACCOUNTS 0
91 INTERNAL COST CENTERS 0
911 PRODUCTION COST CENTER 0
9111 Labor cost allocation 0
```

Each row starts with a numeric account code, followed by a description and a final numeric balance, separated by spaces. Parent accounts must appear before their children. The loader skips lines that do not start with a digit. Generated indented reports are not directly compatible with this input format.

Run on macOS or Linux:

```bash
./accounting_system
```

On Windows, compile with `-o accounting_system.exe` and run the executable. The build command is suggested from the supplied source filenames; it has not been tested here.

## Console interface

```text
===== Lebanese Financial Accounts System =====
1. Create new account
2. Delete existing account
3. Add transaction
4. Delete transaction
5. Search for an account
6. Generate detailed account report
7. Export full chart of accounts
8. Show all transactions for an account
9. Exit program
```

## Reports

Detailed reports contain indented account numbers, descriptions, balances and indexed journal-voucher entries. Filenames combine the selected account number and the first ten description characters, replacing spaces with underscores (for example, `9_INTERNAL_M.txt`). The full chart export uses `accountswithspace_YYYY-MM-DD.txt` and contains account details and balances, not transaction histories.

## Algorithmic complexity

Let N be the number of accounts, d the account-code length, s the number of siblings examined, k the number of transactions in an account, and T the number of transaction records printed. Treat short account codes and individual field operations as constant-cost for these estimates.

| Operation | Complexity |
| --- | --- |
| Recursive account search | O(N) worst case |
| Account insertion | O(N + s), including duplicate and parent searches |
| Account/subtree deletion | O(N) worst case, excluding destruction of stored transaction records |
| Transaction posting | O(dN) worst case for searches, plus amortized O(1) vector append |
| Transaction removal | O(dN + k) worst case, including vector erasure |
| Full chart traversal | O(N) node visits |
| Detailed report traversal | O(N + T) worst case, excluding indentation and text output costs |

## Limitations and future improvements

- Replace machine-specific input paths with portable paths or command-line arguments.
- Validate account codes, positive finite amounts, transaction types and numeric input consistently.
- Restrict detailed reports to the selected subtree: the current recursive report helper also follows the selected node's next siblings.
- Reconcile ancestor balances when accounts with nonzero balances are inserted or deleted; current propagation occurs only on transaction posting and removal.
- Preserve transaction histories across sessions and distinguish reloadable data from human-readable report exports.
- Use explicit ownership semantics or disable copying of `ForestTree` to prevent unsafe shallow copies of owning pointers.
- Consider fixed-point monetary values and immutable audit records for real financial applications.
- Add automated tests for tree operations, transaction reversal and file parsing.

The original project is an accounting-oriented data-structure implementation, not a certified accounting product. The supplied account classification has not been independently verified against official Lebanese accounting standards.

## Author

Maya Halabi
