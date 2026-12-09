// Task 2: Login and Registration System
#include <iostream>
#include <fstream>
#include <string>
#include <functional>
using namespace std;

const string FILE_NAME = "users.txt";

// Turn the password into a number, so the real password is not saved.
// This is for learning only. Real apps need stronger hashing.
string hashPassword(const string &username, const string &password) {
    return to_string(hash<string>{}(username + password));
}

// Find a user in the file. Returns true if found.
bool findUser(const string &username, string &savedHash) {
    ifstream file(FILE_NAME);
    string name, pass;
    while (file >> name >> pass) {
        if (name == username) {
            savedHash = pass;
            return true;
        }
    }
    return false;
}

// Read one full line from the keyboard
string ask(const string &message) {
    cout << message;
    string text;
    if (!getline(cin, text)) exit(0);
    return text;
}

void registerUser() {
    string username = ask("New username: ");
    string password = ask("New password: ");

    if (username.length() < 3 || username.find(' ') != string::npos) {
        cout << "Error: username needs 3 or more characters and no spaces.\n";
        return;
    }
    if (password.length() < 6) {
        cout << "Error: password needs 6 or more characters.\n";
        return;
    }
    string savedHash;
    if (findUser(username, savedHash)) {
        cout << "Error: this username already exists.\n";
        return;
    }

    ofstream file(FILE_NAME, ios::app);
    if (!file) {
        cout << "Error: could not open the file.\n";
        return;
    }
    file << username << " " << hashPassword(username, password) << "\n";
    cout << "Registration successful!\n";
}

void loginUser() {
    string username = ask("Username: ");
    string password = ask("Password: ");

    string savedHash;
    if (findUser(username, savedHash) && savedHash == hashPassword(username, password)) {
        cout << "Login successful! Welcome, " << username << ".\n";
    } else {
        cout << "Error: wrong username or password.\n";
    }
}

int main() {
    while (true) {
        cout << "\n1. Register\n2. Login\n3. Exit\n";
        string choice = ask("Choose: ");
        if (choice == "1") registerUser();
        else if (choice == "2") loginUser();
        else if (choice == "3") break;
        else cout << "Please type 1, 2 or 3.\n";
    }
    return 0;
}
