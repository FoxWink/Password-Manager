#include <climits> // For INT_MAX
#include <iostream> // For cout, cin
#include <limits> // For numeric_limits
#include <sstream> // For stringstream
#include "PasswordManager.h" // For PasswordManager class
using namespace std;

/**
 * Prompts the user for input and ensures it is either 0 or 1.
 */
int getValidInput(const string& prompt) {
    string input;
    int value;

    while (true) {
        cout << prompt;
        getline(cin, input); // Read a full line from stdin

        // Trim leading/trailing whitespace from the input
        input.erase(0, input.find_first_not_of(" \t\r\n"));
        input.erase(input.find_last_not_of(" \t\r\n") + 1);

        // Check if input is "0" or "1"
        if (input == "0" || input == "1") {
            value = stoi(input); // Convert string to int
            return value; // Return once a valid input is found
        } else {
            // If not valid, prompt the user again
            cout << "Invalid input. Please enter 1 (yes) or 0 (no)." << endl;
        }
    }
}

/**
 * Displays the main menu options.
 */
void displayMenu() {
    cout << "1. Generate New Password" << endl;
    cout << "2. Add Password Entry" << endl;
    cout << "3. View Stored Passwords" << endl;
    cout << "4. Retrieve Password" << endl;
    cout << "5. Delete Password Entry" << endl;
    cout << "6. Save and Exit" << endl;
    cout << "Enter your choice: ";
}

/**
 * Shows the menu, reads the user's choice, and validates it.
 */
int getMenuChoice() {
    string input;
    int choice;

    while (true) {
        displayMenu();
        getline(cin, input);

        // Trim whitespace
        input.erase(0, input.find_first_not_of(" \t\r\n"));
        input.erase(input.find_last_not_of(" \t\r\n") + 1);

        // Try to parse the input as an integer choice
        stringstream ss(input);
        if (ss >> choice && ss.eof() && choice >= 1 && choice <= 6) {
            return choice; // Valid menu choice
        } else {
            // If not valid, inform the user and repeat
            cout << "Invalid choice. Please enter a number between 1 and 6." << endl;
        }
    }
}


int main() {
    PasswordManager manager;
    manager.loadFile("passwords.txt"); // Load existing entries at the start

    int choice;
    do {
        choice = getMenuChoice(); // Get the user's chosen menu option

        if (choice == 1) {
            // Generate a new password
            int length;
            cout << "Enter password length: ";
            cin >> length;

            // Validate that length is a positive integer
            while (cin.fail() || length <= 0) {
                cin.clear(); // Clear the error state
                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Remove invalid input
                cout << "Invalid input. Please enter a positive integer for the password length: ";
                cin >> length;
            }
            // Clear any leftover input
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            // Ask whether to include special chars and numbers
            int useSpecialChars = getValidInput("Include special characters (1 for yes, 0 for no): ");
            int useNumbers = getValidInput("Include numbers (1 for yes, 0 for no): ");

            // Generate and show the password
            string password = manager.generatePassword(length, useSpecialChars, useNumbers);
            cout << "Generated Password: " << password << endl;

        } else if (choice == 2) {
            // Add a new password entry
            string website, username, password;
            cout << "Enter website/application name: ";
            getline(cin, website);
            cout << "Enter username: ";
            getline(cin, username);
            cout << "Enter password: ";
            getline(cin, password);

            manager.addPasswordEntry(PasswordEntry(username, password, website));

        } else if (choice == 3) {
            // View all stored passwords
            manager.viewPasswords();

        } else if (choice == 4) {
            // Retrieve a specific password entry
            string website;
            cout << "Enter website/application name: ";
            getline(cin, website);

            PasswordEntry* entry = manager.getPasswordEntry(website);
            if (entry) {
                cout << "Username: " << entry->getUser() << ", Password: " << entry->getPassword() << endl;
            } else {
                cout << "No entry found for \"" << website << "\"." << endl;
            }

        } else if (choice == 5) {
            // Delete a specific password entry
            string website;
            cout << "Enter website/application name: ";
            getline(cin, website);

            manager.deletePasswordEntry(website);

        } else if (choice == 6) {
            // Save current entries and exit
            manager.saveFile("passwords.txt");
            cout << "Passwords saved! Exiting program." << endl;
        }
    } while (choice != 6); // Continue until user chooses to exit

    return 0;
}
