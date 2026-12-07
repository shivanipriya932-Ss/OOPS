#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <ctime>
#include <iomanip>
#include <cstdlib>
using namespace std;

string getDate()
{
    time_t now = time(0);
    tm *t = localtime(&now);
    char date[20];
    strftime(date, 20, "%Y-%m-%d", t);
    return string(date);
}

class SavingsAcc;
class CurrentAcc;

class LedgerManager
{
public:

    static void save(int from, int to,
                     double amount, string status,
                     string message)
    {
        ofstream file("ledger.txt", ios::app);

        file << getDate() << "|"
             << from << "|"
             << to << "|"
             << fixed << setprecision(2) << amount << "|"
             << status << "|"
             << message << endl;

        file.close();
    }

    static void statement(int number)
    {
        ifstream file("ledger.txt");

        string line;
        bool found = false;

        cout << "\n========== ACCOUNT STATEMENT ==========\n";
        cout << "Account Number: " << number << endl;

        while (getline(file, line))
        {
            stringstream ss(line);

            string date, from, to;
            string amount, status, message;

            getline(ss, date, '|');
            getline(ss, from, '|');
            getline(ss, to, '|');
            getline(ss, amount, '|');
            getline(ss, status, '|');
            getline(ss, message);

            if (atoi(from.c_str()) == number ||
                atoi(to.c_str()) == number)
            {
                found = true;

                cout << "\nDate: " << date;
                cout << "\nFrom: " << from;
                cout << "\nTo: " << to;
                cout << "\nAmount: Rs." << amount;
                cout << "\nStatus: " << status;
                cout << "\nMessage: " << message;
                cout << "\n-----------------------------\n";
            }
        }

        if (!found)
            cout << "No transactions found!\n";

        file.close();
    }
};

class SavingsAcc
{
private:

    int accNo;
    double balance;
    double dailyTransfer;
    string lastDate;

public:

    SavingsAcc(int no, double bal)
    {
        accNo = no;
        balance = bal;
        dailyTransfer = 0;
        lastDate = getDate();
    }

    void resetLimit()
    {
        if (lastDate != getDate())
        {
            dailyTransfer = 0;
            lastDate = getDate();
        }
    }

    void display()
    {
        cout << "\nSavings Account: " << accNo;
        cout << "\nBalance: Rs." << balance << endl;
    }

    friend void savingsToCurrent(
        SavingsAcc &, CurrentAcc &, double);

    friend void currentToSavings(
        CurrentAcc &, SavingsAcc &, double);
};

class CurrentAcc
{
private:

    int accNo;
    double balance;
    double dailyTransfer;
    string lastDate;

public:

    CurrentAcc(int no, double bal)
    {
        accNo = no;
        balance = bal;
        dailyTransfer = 0;
        lastDate = getDate();
    }

    void resetLimit()
    {
        if (lastDate != getDate())
        {
            dailyTransfer = 0;
            lastDate = getDate();
        }
    }

    void display()
    {
        cout << "\nCurrent Account: " << accNo;
        cout << "\nBalance: Rs." << balance << endl;
    }

    friend void savingsToCurrent(
        SavingsAcc &, CurrentAcc &, double);

    friend void currentToSavings(
        CurrentAcc &, SavingsAcc &, double);
};

// Savings to Current
void savingsToCurrent(
    SavingsAcc &s, CurrentAcc &c, double amount)
{
    s.resetLimit();

    string error = "";

    if (amount <= 0)
        error = "Invalid amount";

    else if (s.balance - amount < 1000)
        error = "Minimum balance of Rs.1000 required";

    else if (s.dailyTransfer + amount > 20000)
        error = "Daily transfer limit exceeded";

    if (error == "")
    {
        s.balance -= amount;
        c.balance += amount;
        s.dailyTransfer += amount;

        LedgerManager::save(
            s.accNo, c.accNo, amount,
            "SUCCESS", "Transfer completed");

        cout << "\nTransfer Successful!\n";
    }
    else
    {
        LedgerManager::save(
            s.accNo, c.accNo, amount,
            "FAILED", error);

        cout << "\nTransfer Failed: " << error << endl;
    }
}

// Current to Savings
void currentToSavings(
    CurrentAcc &c, SavingsAcc &s, double amount)
{
    c.resetLimit();

    string error = "";

    if (amount <= 0)
        error = "Invalid amount";

    else if (c.balance - amount < 1000)
        error = "Minimum balance of Rs.1000 required";

    else if (c.dailyTransfer + amount > 50000)
        error = "Daily transfer limit exceeded";

    if (error == "")
    {
        c.balance -= amount;
        s.balance += amount;
        c.dailyTransfer += amount;

        LedgerManager::save(
            c.accNo, s.accNo, amount,
            "SUCCESS", "Transfer completed");

        cout << "\nTransfer Successful!\n";
    }
    else
    {
        LedgerManager::save(
            c.accNo, s.accNo, amount,
            "FAILED", error);

        cout << "\nTransfer Failed: " << error << endl;
    }
}

int main()
{
    SavingsAcc s1(1001, 30000);
    CurrentAcc c1(2001, 50000);

    int choice, acc;
    double amount;

    do
    {
        cout << "\n\n================================";
        cout << "\n       BANKING SYSTEM";
        cout << "\n================================";
        cout << "\n1. Account Details";
        cout << "\n2. Savings To Current Transfer";
        cout << "\n3. Current To Savings Transfer";
        cout << "\n4. View Account Statement";
        cout << "\n5. Exit";
        cout << "\nEnter Choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nInvalid input!\n";
            continue;
        }

        switch (choice)
        {
            case 1:

                s1.display();
                c1.display();
                break;

            case 2:

                cout << "\nEnter Amount: ";

                if (!(cin >> amount))
                {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Invalid amount!\n";
                    break;
                }

                savingsToCurrent(s1, c1, amount);
                break;

            case 3:

                cout << "\nEnter Amount: ";

                if (!(cin >> amount))
                {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Invalid amount!\n";
                    break;
                }

                currentToSavings(c1, s1, amount);
                break;

            case 4:

                cout << "\nEnter Account Number: ";
                cin >> acc;

                if (acc == 1001 || acc == 2001)
                    LedgerManager::statement(acc);
                else
                    cout << "\nAccount Not Found!\n";

                break;

            case 5:

                cout << "\nThank You For Using Banking System!\n";
                break;

            default:

                cout << "\nInvalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}