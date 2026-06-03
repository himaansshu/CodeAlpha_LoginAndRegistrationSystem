#include <iostream>
#include <fstream>
using namespace std;

class temp {
    string userName, Email, password;
    string searchName, searchPass, searchEmail;
    fstream file;

public:
    void login();
    void signUP();
    void forgot();
} obj;

// ---------------- SIGN UP ----------------

void temp::signUP() {
    cout << "\nEnter Your User Name :: ";
    getline(cin, searchName);

    cout << "Enter Your Email Address :: ";
    getline(cin, Email);

    cout << "Enter Your Password :: ";
    getline(cin, password);

    // ---------------- CHECK DUPLICATE USERNAME ----------------
    file.open("loginData.txt", ios::in);

    bool exists = false;

    while (getline(file, userName, '*') &&
           getline(file, Email, '*') &&
           getline(file, password)) {

        if (userName == searchName) {
            exists = true;
            break;
        }
    }

    file.close();

    if (exists) {
        cout << "\nUsername already exists! Try another one.\n";
        return;
    }

    // ---------------- SAVE DATA ----------------
    file.open("loginData.txt", ios::out | ios::app);
    file << searchName << "*" << Email << "*" << password << endl;
    file.close();

    cout << "\nSignup Successful!\n";
}

// ---------------- LOGIN ----------------

void temp::login() {
    cout << "\n---------- LOGIN ----------\n";

    cout << "Enter Username :: ";
    getline(cin, searchName);

    cout << "Enter Password :: ";
    getline(cin, searchPass);

    file.open("loginData.txt", ios::in);

    bool found = false;

    while (getline(file, userName, '*') &&
           getline(file, Email, '*') &&
           getline(file, password)) {

        if (userName == searchName && password == searchPass) {
            cout << "\nLogin Successful!\n";
            cout << "Username :: " << userName << endl;
            cout << "Email    :: " << Email << endl;

            found = true;
            break;
        }
    }

    file.close();

    if (!found) {
        cout << "\nInvalid Username or Password!\n";
    }
}

// ---------------- FORGOT PASSWORD ----------------

void temp::forgot() {
    cout << "\nEnter Your Username :: ";
    getline(cin, searchName);

    cout << "Enter Your Email :: ";
    getline(cin, searchEmail);

    file.open("loginData.txt", ios::in);

    bool found = false;

    while (getline(file, userName, '*') &&
           getline(file, Email, '*') &&
           getline(file, password)) {

        if (userName == searchName && Email == searchEmail) {
            cout << "\nAccount Found!\n";
            cout << "Your Password :: " << password << endl;

            found = true;
            break;
        }
    }

    file.close();

    if (!found) {
        cout << "\nAccount Not Found!\n";
    }
}

// ---------------- MAIN MENU ----------------

int main() {
    char choice;

    while (true) {
        cout << "\n========================";
        cout << "\n   LOGIN SYSTEM MENU";
        cout << "\n========================";
        cout << "\n1 - Login";
        cout << "\n2 - Sign Up";
        cout << "\n3 - Forgot Password";
        cout << "\n4 - Exit";
        cout << "\nEnter Your Choice :: ";
        cin >> choice;

        cin.ignore();

        switch (choice) {
            case '1':
                obj.login();
                break;

            case '2':
                obj.signUP();
                break;

            case '3':
                obj.forgot();
                break;

            case '4':
                cout << "\nExiting Program...\n";
                return 0;

            default:
                cout << "\nInvalid Choice!\n";
        }
    }
}