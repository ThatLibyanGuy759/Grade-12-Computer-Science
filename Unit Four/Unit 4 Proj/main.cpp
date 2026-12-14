#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "BankTemplate.hpp"

using namespace std;

const string dataFile = "accounts.txt";

bool readLine(const string& prompt, string& value) {
    cout << prompt;
    return static_cast<bool>(getline(cin, value));
}

bool readAmount(const string& prompt, double& amount) {
    string input;
    if (!readLine(prompt, input)) {
        return false;
    }

    istringstream parser(input);
    string extra;
    if (!(parser >> amount) || (parser >> extra)) {
        cout << "Enter a valid number.\n";
        return false;
    }
    return true;
}

void printAccount(const Account& account) {
    cout << left << setw(24) << account.getName()
              << setw(14) << account.getAccountNumber()
              << "$" << fixed << setprecision(2) << account.getBalance()
              << defaultfloat << '\n';
}

void listAccounts(const Bank& bank) {
    if (bank.getAccounts().empty()) {
        cout << "There are no accounts.\n";
        return;
    }

    cout << left << setw(24) << "Name"
              << setw(16) << "Account number" << "Balance\n";
    for (const Account& account : bank.getAccounts()) {
        printAccount(account);
    }
}

void showMenu() {
    cout << "\n1. Add account\n"
              << "2. Remove account\n"
              << "3. List accounts\n"
              << "4. Search by name\n"
              << "5. Search by account number\n"
              << "6. Sort accounts\n"
              << "7. Deposit or withdraw\n"
              << "8. Save accounts\n"
              << "9. Load accounts\n"
              << "0. Exit\n";
}

int main() {
    Bank bank;
    string error;
    if (bank.loadFromFile(dataFile, error)) {
        cout << bank.getAccounts().size() << " account(s) loaded from " << dataFile << ".\n";
    } else {
        cout << "Could not load " << dataFile << ": " << error
                  << " Starting with an empty account list.\n";
    }

    string choiceText;
    while (true) {
        showMenu();
        if (!readLine("Choose an option: ", choiceText)) {
            cout << "\nExiting.\n";
            break;
        }

        istringstream choiceInput(choiceText);
        int choice;
        string extra;
        if (!(choiceInput >> choice) || (choiceInput >> extra)) {
            cout << "Enter a menu number from 0 to 9.\n";
            continue;
        }

        if (choice == 0) {
            cout << "Exiting. Save any changes before leaving.\n";
            break;
        } else if (choice == 1) {
            string name;
            string number;
            double balance;
            if (!readLine("Name: ", name) || !readLine("10-digit account number: ", number)
                || !readAmount("Opening balance: $", balance)) {
                if (!cin) {
                    break;
                }
                continue;
            }

            if (bank.addAccount(Account(name, number, balance), error)) {
                cout << "Account added.\n";
            } else {
                cout << error << '\n';
            }
        } else if (choice == 2) {
            string number;
            if (!readLine("Account number to remove: ", number)) {
                break;
            }
            if (bank.removeAccountByNumber(number, error)) {
                cout << "Account removed.\n";
            } else {
                cout << error << '\n';
            }
        } else if (choice == 3) {
            listAccounts(bank);
        } else if (choice == 4) {
            string name;
            if (!readLine("Name to search for: ", name)) {
                break;
            }
            const vector<Account> matches = bank.findByName(name);
            if (matches.empty()) {
                cout << "No matching accounts found.\n";
            } else {
                for (const Account& account : matches) {
                    printAccount(account);
                }
            }
        } else if (choice == 5) {
            string number;
            if (!readLine("Account number to search for: ", number)) {
                break;
            }
            Account* account = bank.findByAccountNumber(number);
            if (account == NULL) {
                cout << "No account has that number.\n";
            } else {
                printAccount(*account);
            }
        } else if (choice == 6) {
            cout << "Sort by: 1. Name  2. Account number  3. Balance\n";
            string sortText;
            if (!readLine("Choose a sort order: ", sortText)) {
                break;
            }
            istringstream sortInput(sortText);
            int sortChoice;
            if (!(sortInput >> sortChoice) || (sortInput >> extra)) {
                cout << "Invalid sort option.\n";
                continue;
            }
            if (sortChoice == 1) {
                bank.sortByName();
            } else if (sortChoice == 2) {
                bank.sortByAccountNumber();
            } else if (sortChoice == 3) {
                bank.sortByBalance();
            } else {
                cout << "Invalid sort option.\n";
                continue;
            }
            cout << "Accounts sorted.\n";
        } else if (choice == 7) {
            string number;
            if (!readLine("Account number: ", number)) {
                break;
            }
            Account* account = bank.findByAccountNumber(number);
            if (account == NULL) {
                cout << "No account has that number.\n";
                continue;
            }

            string action;
            if (!readLine("Enter D to deposit or W to withdraw: ", action)) {
                break;
            }
            double amount;
            if (!readAmount("Amount: $", amount)) {
                if (!cin) {
                    break;
                }
                continue;
            }

            bool updated = false;
            if (action == "D" || action == "d") {
                updated = account->deposit(amount);
            } else if (action == "W" || action == "w") {
                updated = account->withdraw(amount);
            } else {
                cout << "Choose D to deposit or W to withdraw.\n";
                continue;
            }

            if (updated) {
                cout << "Balance updated. New balance: $" << fixed
                          << setprecision(2) << account->getBalance()
                          << defaultfloat << '\n';
            } else {
                cout << "Enter a positive amount; withdrawals cannot exceed the balance.\n";
            }
        } else if (choice == 8) {
            if (bank.saveToFile(dataFile, error)) {
                cout << "Accounts saved to " << dataFile << ".\n";
            } else {
                cout << "Could not save accounts: " << error << '\n';
            }
        } else if (choice == 9) {
            if (bank.loadFromFile(dataFile, error)) {
                cout << bank.getAccounts().size() << " account(s) loaded from " << dataFile << ".\n";
            } else {
                cout << "Could not load accounts: " << error << '\n';
            }
        } else {
            cout << "Enter a menu number from 0 to 9.\n";
        }
    }

    return 0;
}