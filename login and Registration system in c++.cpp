#include <iostream>
#include <fstream>
#include <string>

using namespace std;
bool isUsernameExists(string username) {
    ifstream file("users.txt");
    string storedUser, storedPass;

    while (file >> storedUser >> storedPass) {
        if (storedUser == username) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

void registerUser() {
    string username, password;

    cout << "\n=============== Registration =============\n";
    cout << "Enter Username: ";
    cin >> username;
    cout << "Enter Password: ";
    cin >> password;

    if (username.empty() || password.empty()) {
        cout << "Error: Username and Password cannot be empty!\n";
        return;
    }
    
    if (isUsernameExists(username)) {
        cout << "Error: Username already exists! Try another.\n";
        return;
    }
    
    ofstream file("users.txt", ios::app);
    file << username << " " << password << endl;
    file.close();

    cout << "Registration Successful!\n";
}

void loginUser() {
    string username, password;
    string storedUser, storedPass;
    bool found = false;

    cout << "\n================ Login ================\n";
    cout << "Enter Username: ";
    cin >> username;
    cout << "Enter Password: ";
    cin >> password;

    ifstream file("users.txt");

    while (file >> storedUser >> storedPass) {
        if (storedUser == username && storedPass == password) {
            found = true;
            break;
        }
    }
    file.close();

    if (found)
        cout << "Login Successful! Welcome " << username << " 🎉\n";
    else
        cout << "Error: Invalid Username or Password!\n";
}

int main() {
    int choice;

    do {
        cout << "\n====== LOGI & REGISTRATION SYSTEM =====\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                cout << "Exiting Program...\n";
                break;
            default:
                cout << "❌ Invalid Choice! Try again.\n";
        }

    } while (choice != 3);

    return 0;
}