#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <openssl/sha.h> // For SHA256 hashing (requires OpenSSL library)

using namespace std;

// Function to hash a password using SHA256
string sha256(const string& str) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256((unsigned char*)str.c_str(), str.size(), hash);
    stringstream ss;
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        ss << hex << setw(2) << setfill('0') << (int)hash[i];
    }
    return ss.str();
}

// Check if username already exists in users.txt
bool usernameExists(const string& username) {
    ifstream file("users.txt");
    string user, pass;
    while (file >> user >> pass) {
        if (user == username) return true;
    }
    return false;
}

// Registration function
void registerUser() {
    string username, password;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password (min 6 chars): ";
    cin >> password;

    if (username.empty() || password.length() < 6) {
        cout << "Invalid username or password length too short!\n";
        return;
    }

    if (usernameExists(username)) {
        cout << "Error: Username already exists!\n";
        return;
    }

    string hashedPass = sha256(password);
    ofstream file("users.txt", ios::app);
    file << username << " " << hashedPass << "\n";
    file.close();

    cout << "Registration successful!\n";
}

// Login function
void loginUser() {
    string username, password;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    string hashedPass = sha256(password);

    ifstream file("users.txt");
    string user, pass;
    bool found = false;

    while (file >> user >> pass) {
        if (user == username && pass == hashedPass) {
            found = true;
            break;
        }
    }
    file.close();

    if (found)
        cout << "Login successful! Welcome, " << username << ".\n";
    else
        cout << "Error: Invalid username or password!\n";
}

int main() {
    int choice;
    do {
        cout << "\n1. Register\n2. Login\n3. Exit\nEnter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: registerUser(); break;
            case 2: loginUser(); break;
            case 3: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 3);

    return 0;
}
