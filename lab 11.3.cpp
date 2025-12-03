#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <limits>

using namespace std;

// Створення нового файлу зі списком переказів
void CreateTransfersFile(const char* fname) {
    ofstream fout(fname);
    if (!fout.is_open()) {
        cout << "Cannot open file for writing!\n";
        return;
    }

    string payer, receiver;
    double amount;
    char ch;
    do {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter payer account: ";
        getline(cin, payer);
        cout << "Enter receiver account: ";
        getline(cin, receiver);
        cout << "Enter amount in UAH: ";
        while (!(cin >> amount) || amount <= 0) {
            cout << "Invalid amount. Try again: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        fout << payer << " " << receiver << " " << amount << endl;
        cout << "Add another transfer? (y/n): ";
        cin >> ch;
    } while (ch == 'y' || ch == 'Y');

    fout.close();
}

// Перегляд файлу
void PrintTransfersFile(const char* fname) {
    ifstream fin(fname);
    if (!fin.is_open()) {
        cout << "Cannot open file for reading!\n";
        return;
    }

    string payer, receiver;
    double amount;
    while (fin >> payer >> receiver >> amount) {
        cout << "Payer: " << payer << ", Receiver: " << receiver
            << ", Amount: " << amount << " UAH\n";
    }

    fin.close();
}

// Додавання нового переказу
void AddTransfer(const char* fname) {
    ofstream fout(fname, ios::app);
    if (!fout.is_open()) {
        cout << "Cannot open file for appending!\n";
        return;
    }

    string payer, receiver;
    double amount;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter payer account: ";
    getline(cin, payer);
    cout << "Enter receiver account: ";
    getline(cin, receiver);
    cout << "Enter amount in UAH: ";
    while (!(cin >> amount) || amount <= 0) {
        cout << "Invalid amount. Try again: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    fout << payer << " " << receiver << " " << amount << endl;

    fout.close();
}

// Обчислення загальної суми, знятої з рахунку конкретного платника
double CalculatePayerTotal(const char* fname, const string& payerAccount) {
    ifstream fin(fname);
    if (!fin.is_open()) {
        return -1; // не вдалося відкрити файл
    }

    string payer, receiver;
    double amount;
    double total = 0;
    bool found = false;

    while (fin >> payer >> receiver >> amount) {
        if (payer == payerAccount) {
            total += amount;
            found = true;
        }
    }

    fin.close();
    return found ? total : 0; // якщо не знайдено, повертаємо 0
}

// Меню
void ShowMenu() {
    cout << "\n--- Menu ---\n";
    cout << "1. Create new transfers file\n";
    cout << "2. View transfers file\n";
    cout << "3. Add transfer\n";
    cout << "4. Calculate total for payer\n";
    cout << "0. Exit\n";
    cout << "Choose option: ";
}

int main() {
    char filename[100];
    cout << "Enter filename for transfers: ";
    cin >> filename;

    int choice;
    do {
        ShowMenu();
        while (!(cin >> choice)) {
            cout << "Invalid input. Enter number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice) {
        case 1:
            CreateTransfersFile(filename);
            break;
        case 2:
            PrintTransfersFile(filename);
            break;
        case 3:
            AddTransfer(filename);
            break;
        case 4: {
            string account;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter payer account to calculate total: ";
            getline(cin, account);
            double total = CalculatePayerTotal(filename, account);
            if (total == 0)
                cout << "No transfers found for this payer.\n";
            else
                cout << "Total amount withdrawn from " << account << " = " << total << " UAH\n";
            break;
        }
        case 0:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid option. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
