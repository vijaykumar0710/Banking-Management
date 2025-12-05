#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>

using namespace std;

// --- BankAccount Class ------
class BankAccount
{
private:
  long accountNumber;
  string firstName;
  string lastName;
  double balance;

public:
  // Constructor
  BankAccount(long accNo, const string &fname, const string &lname, double bal)
      : accountNumber(accNo), firstName(fname), lastName(lname), balance(bal) {}

  // Default constructor for temporary objects or when reading from file
  BankAccount() : accountNumber(0), balance(0.0) {}

  // Accessor methods
  long getAccNum() const { return accountNumber; }
  string getFirstName() const { return firstName; }
  string getLastName() const { return lastName; }
  double getBalance() const { return balance; }

  // Mutator methods (Core features: deposit, withdraw)
  void Deposit(double amount)
  {
    if (amount > 0)
    {
      balance += amount;
      cout << "\n\tDeposit successful. Current Balance: $" << fixed << setprecision(2) << balance << endl;
    }
    else
    {
      cout << "\n\tError: Deposit amount must be positive." << endl;
    }
  }

  void Withdraw(double amount)
  {
    if (amount > 0)
    {
      if (balance >= amount)
      {
        balance -= amount;
        cout << "\n\tWithdrawal successful. Remaining Balance: $" << fixed << setprecision(2) << balance << endl;
      }
      else
      {
        cout << "\n\tError: Insufficient balance. Withdrawal failed." << endl;
      }
    }
    else
    {
      cout << "\n\tError: Withdrawal amount must be positive." << endl;
    }
  }

  // Display account details
  void displayAccount() const
  {
    cout << "\n=========================================";
    cout << "\n\tAccount No: " << accountNumber;
    cout << "\n\tName: " << firstName << " " << lastName;
    cout << "\n\tBalance: $" << fixed << setprecision(2) << balance;
    cout << "\n=========================================\n";
  }

  // Convert object data to a file-readable string format
  string toString() const
  {
    stringstream ss;
    // Format: AccountNum FirstName LastName Balance
    ss << accountNumber << " " << firstName << " " << lastName << " " << fixed << setprecision(2) << balance;
    return ss.str();
  }

  // Utility function to generate a unique account number (simple timestamp-based)
  static long generateUniqueAccNum()
  {
    return (long)time(0);
  }
};

// --- File Handling Functions ---

const string FILENAME = "bank_records.txt";

// Reads all accounts from the file into a vector
vector<BankAccount> loadAccounts()
{
  vector<BankAccount> accounts;
  ifstream inputFile(FILENAME);
  long accNo;
  string fName, lName;
  double balance;

  if (inputFile.is_open())
  {
    // Read file line by line
    while (inputFile >> accNo >> fName >> lName >> balance)
    {
      accounts.emplace_back(accNo, fName, lName, balance);
    }
    inputFile.close();
  }
  else
  {
    // If file doesn't exist, create it (or just note that no records exist)
    cout << "\n\tBank record file not found. Creating a new one." << endl;
  }
  return accounts;
}

// Writes the vector of accounts back to the file
void saveAccounts(const vector<BankAccount> &accounts)
{
  ofstream outputFile(FILENAME);
  if (outputFile.is_open())
  {
    for (const auto &account : accounts)
    {
      outputFile << account.toString() << endl;
    }
    outputFile.close();
    // cout << "\n\tAll account changes saved successfully to " << FILENAME << endl;
  }
  else
  {
    cerr << "\n\tError: Unable to open file for saving!" << endl;
  }
}

// --- Main Application Functions ---

void createAccount(vector<BankAccount> &accounts)
{
  long accNo = BankAccount::generateUniqueAccNum();
  string fName, lName;
  double initialBalance;

  cout << "\n\t--- Create New Account ---";
  cout << "\n\tEnter First Name: ";
  cin >> fName;
  cout << "\tEnter Last Name: ";
  cin >> lName;
  cout << "\tEnter Initial Balance: $";
  cin >> initialBalance;

  // Input validation
  if (initialBalance < 0)
  {
    cout << "\n\tError: Initial balance cannot be negative. Account creation failed." << endl;
    return;
  }

  BankAccount newAccount(accNo, fName, lName, initialBalance);
  accounts.push_back(newAccount);
  saveAccounts(accounts); // Save immediately after creation
  cout << "\n\tSuccessfully created account for " << fName << " " << lName << " with Account No: " << accNo << endl;
}

void performTransaction(vector<BankAccount> &accounts, bool isDeposit)
{
  long accNo;
  double amount;

  cout << (isDeposit ? "\n\t--- Deposit Money ---" : "\n\t--- Withdraw Money ---");
  cout << "\n\tEnter Account Number: ";
  cin >> accNo;
  cout << "\tEnter Amount: $";
  cin >> amount;

  auto it = accounts.begin();
  while (it != accounts.end())
  {
    if (it->getAccNum() == accNo)
    {
      if (isDeposit)
      {
        it->Deposit(amount);
      }
      else
      {
        it->Withdraw(amount);
      }
      saveAccounts(accounts); // Save after transaction
      return;
    }
    ++it;
  }

  cout << "\n\tError: Account with number " << accNo << " not found." << endl;
}

void checkBalance(const vector<BankAccount> &accounts)
{
  long accNo;
  cout << "\n\t--- Balance Inquiry ---";
  cout << "\n\tEnter Account Number: ";
  cin >> accNo;

  for (const auto &account : accounts)
  {
    if (account.getAccNum() == accNo)
    {
      account.displayAccount();
      return;
    }
  }

  cout << "\n\tError: Account with number " << accNo << " not found." << endl;
}

void displayAllAccounts(const vector<BankAccount> &accounts)
{
  cout << "\n\t=========================================================================";
  cout << "\n\t|                           ALL BANK ACCOUNTS                           |";
  cout << "\n\t=========================================================================";
  cout << "\n\t| " << left << setw(15) << "Account No."
       << " | " << setw(15) << "First Name"
       << " | " << setw(15) << "Last Name"
       << " | " << setw(10) << "Balance" << " |";
  cout << "\n\t=========================================================================";

  if (accounts.empty())
  {
    cout << "\n\t| No accounts found in the system.                                      |";
  }
  else
  {
    for (const auto &account : accounts)
    {
      cout << "\n\t| " << left << setw(15) << account.getAccNum()
           << " | " << setw(15) << account.getFirstName()
           << " | " << setw(15) << account.getLastName()
           << " | $" << fixed << setprecision(2) << setw(9) << account.getBalance() << " |";
    }
  }
  cout << "\n\t=========================================================================\n";
}

// --- Main Menu and Execution ---

void showMenu()
{
  cout << "\n\n\t\t\t=========================================";
  cout << "\n\t\t\t|   C++ CONSOLE BANKING MANAGEMENT SYSTEM   |";
  cout << "\n\t\t\t=========================================";
  cout << "\n\t\t\t| 1. Create New Account                   |";
  cout << "\n\t\t\t| 2. Deposit Amount                       |";
  cout << "\n\t\t\t| 3. Withdraw Amount                      |";
  cout << "\n\t\t\t| 4. Balance Inquiry                      |";
  cout << "\n\t\t\t| 5. View All Accounts                    |";
  cout << "\n\t\t\t| 6. Exit                                 |";
  cout << "\n\t\t\t=========================================";
  cout << "\n\t\t\tEnter your choice: ";
}

int main()
{
  // Seed the random number generator for unique account numbers
  srand(time(0));

  // Load existing accounts from the file
  vector<BankAccount> accounts = loadAccounts();
  int choice;

  do
  {
    showMenu();
    cin >> choice;

    if (cin.fail())
    {
      cout << "\n\tInvalid input. Please enter a number." << endl;
      cin.clear();
      cin.ignore(10000, '\n');
      continue;
    }

    switch (choice)
    {
    case 1:
      createAccount(accounts);
      break;
    case 2:
      performTransaction(accounts, true); // Deposit
      break;
    case 3:
      performTransaction(accounts, false); // Withdraw
      break;
    case 4:
      checkBalance(accounts);
      break;
    case 5:
      displayAllAccounts(accounts);
      break;
    case 6:
      cout << "\n\tThank you for using the Banking System. Goodbye!\n"
           << endl;
      break;
    default:
      cout << "\n\tInvalid choice. Please enter a number between 1 and 6." << endl;
    }
  } while (choice != 6);

  return 0;
}