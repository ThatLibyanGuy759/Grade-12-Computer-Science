#ifndef BANKTEMPLATE_HPP
#define BANKTEMPLATE_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <limits>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

class Account {
private:
    string name;
    string accountNumber;
    double balance;

public:
    Account(const string& accountName, const string& number, double openingBalance)
        : name(accountName), accountNumber(number), balance(openingBalance) {}

    const string& getName() const {
        return name;
    }

    const string& getAccountNumber() const {
        return accountNumber;
    }

    double getBalance() const {
        return balance;
    }

    bool deposit(double amount) {
        if (!isfinite(amount) || amount <= 0.0 || !isfinite(balance + amount)) {
            return false;
        }

        balance += amount;
        return true;
    }

    bool withdraw(double amount) {
        if (!isfinite(amount) || amount <= 0.0 || amount > balance) {
            return false;
        }

        balance -= amount;
        return true;
    }
};

namespace bank_detail {
inline string lowercase(const string& value) {
    string result = value;
    transform(result.begin(), result.end(), result.begin(), [](unsigned char character) {
        return static_cast<char>(tolower(character));
    });
    return result;
}

inline bool isValidName(const string& name) {
    return name.find_first_not_of(" \t\r\n") != string::npos
        && name.find_first_of("\t\r\n") == string::npos;
}

inline bool isValidAccountNumber(const string& number) {
    return number.size() == 10
        && all_of(number.begin(), number.end(), [](char character) {
            return character >= '0' && character <= '9';
        });
}

inline bool isValidBalance(double amount) {
    return isfinite(amount) && amount >= 0.0;
}
}

class Bank {
private:
    vector<Account> accounts;

    static bool isValidAccount(const Account& account) {
        return bank_detail::isValidName(account.getName())
            && bank_detail::isValidAccountNumber(account.getAccountNumber())
            && bank_detail::isValidBalance(account.getBalance());
    }

public:
    const vector<Account>& getAccounts() const {
        return accounts;
    }

    bool addAccount(const Account& account, string& error) {
        if (!isValidAccount(account)) {
            error = "Enter a non-empty name, a 10-digit account number, and a non-negative balance.";
            return false;
        }

        if (findByAccountNumber(account.getAccountNumber()) != NULL) {
            error = "That account number already exists.";
            return false;
        }

        accounts.push_back(account);
        return true;
    }

    bool removeAccountByNumber(const string& number, string& error) {
        Account* account = findByAccountNumber(number);
        if (account == NULL) {
            error = "No account has that number.";
            return false;
        }

        accounts.erase(find_if(accounts.begin(), accounts.end(), [account](const Account& candidate) {
            return &candidate == account;
        }));
        return true;
    }

    vector<Account> findByName(const string& name) const {
        vector<Account> matches;
        const string searchName = bank_detail::lowercase(name);

        for (const Account& account : accounts) {
            if (bank_detail::lowercase(account.getName()) == searchName) {
                matches.push_back(account);
            }
        }

        return matches;
    }

    Account* findByAccountNumber(const string& number) {
        sortByAccountNumber();
        vector<Account>::iterator result = lower_bound(
            accounts.begin(), accounts.end(), number,
            [](const Account& account, const string& value) {
                return account.getAccountNumber() < value;
            });

        if (result != accounts.end() && result->getAccountNumber() == number) {
            return &*result;
        }
        return NULL;
    }

    void sortByName() {
        sort(accounts.begin(), accounts.end(), [](const Account& left, const Account& right) {
            const string leftName = bank_detail::lowercase(left.getName());
            const string rightName = bank_detail::lowercase(right.getName());
            if (leftName != rightName) {
                return leftName < rightName;
            }
            return left.getAccountNumber() < right.getAccountNumber();
        });
    }

    void sortByAccountNumber() {
        sort(accounts.begin(), accounts.end(), [](const Account& left, const Account& right) {
            return left.getAccountNumber() < right.getAccountNumber();
        });
    }

    void sortByBalance() {
        sort(accounts.begin(), accounts.end(), [](const Account& left, const Account& right) {
            if (left.getBalance() != right.getBalance()) {
                return left.getBalance() < right.getBalance();
            }
            return left.getAccountNumber() < right.getAccountNumber();
        });
    }

    bool saveToFile(const string& filename, string& error) const {
        ofstream output(filename.c_str(), ios::out | ios::trunc);
        if (!output) {
            error = "Could not open the file for writing.";
            return false;
        }

        output << setprecision(numeric_limits<double>::max_digits10);
        for (const Account& account : accounts) {
            output << account.getName() << '\t'
                   << account.getAccountNumber() << '\t'
                   << account.getBalance() << '\n';
        }

        if (!output) {
            error = "An error occurred while writing the file.";
            return false;
        }
        return true;
    }

    bool loadFromFile(const string& filename, string& error) {
        ifstream input(filename.c_str());
        if (!input) {
            error = "Could not open the file for reading.";
            return false;
        }

        vector<Account> loadedAccounts;
        set<string> accountNumbers;
        string line;
        size_t lineNumber = 0;

        while (getline(input, line)) {
            ++lineNumber;
            if (line.empty()) {
                continue;
            }

            istringstream row(line);
            string name;
            string number;
            string balanceText;
            string extra;
            double balance;

            if (!getline(row, name, '\t')
                || !getline(row, number, '\t')
                || !getline(row, balanceText)
                || getline(row, extra, '\t')) {
                error = "Invalid account data on line " + to_string(lineNumber) + ".";
                return false;
            }

            istringstream balanceInput(balanceText);
            if (!(balanceInput >> balance) || (balanceInput >> extra)
                || !bank_detail::isValidName(name)
                || !bank_detail::isValidAccountNumber(number)
                || !bank_detail::isValidBalance(balance)
                || !accountNumbers.insert(number).second) {
                error = "Invalid or duplicate account data on line " + to_string(lineNumber) + ".";
                return false;
            }

            loadedAccounts.push_back(Account(name, number, balance));
        }

        if (input.bad()) {
            error = "An error occurred while reading the file.";
            return false;
        }

        accounts.swap(loadedAccounts);
        return true;
    }
};

#endif