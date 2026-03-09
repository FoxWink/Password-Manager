#include <algorithm> // For remove_if (used to find entries to delete)
#include <chrono>    // For system_clock (used for random seed generation)
#include <cctype>    // For isspace (used in input trimming)
#include <climits>   // For numeric_limits
#include <fstream>   // For file I/O
#include <iostream>  // For cout, cin
#include <limits>    // For numeric_limits
#include <random>    // For random number generation
#include <sstream>   // For stringstream
#include "PasswordManager.h" 

using namespace std;

/**
 * Performs XOR encryption/decryption on the given input string using a provided key.
 */
std::string xorEncryptDecrypt(const std::string& input, char key) {
    std::string result = input;
    for (char& c : result) {
        c ^= key; // XOR each character with the key
    }
    return result;
}

/**
 * Attempts to add a new PasswordEntry. If an entry for the same website already exists,
 * the user can choose to update it or leave it unchanged.
 */
void PasswordManager::addPasswordEntry(const PasswordEntry& entry) {
    for (auto& existingEntry : passwordList) {
        if (existingEntry.getWebsite() == entry.getWebsite()) {
            cout << "An entry for \"" << entry.getWebsite() << "\" already exists." << endl;

            // Prompt the user if they want to update the existing entry
            int choice = -1;
            while (choice != 0 && choice != 1) {
                cout << "Would you like to update it? (1 for yes, 0 for no): ";

                string input;
                if (!getline(cin, input)) {
                    // Handle input error (e.g., EOF)
                    cin.clear();
                    cout << "\nInput error. Please try again." << endl;
                    continue;
                }

                // Trim whitespace
                input.erase(0, input.find_first_not_of(" \t\r\n"));
                input.erase(input.find_last_not_of(" \t\r\n") + 1);

                if (input == "1") {
                    choice = 1;
                } else if (input == "0") {
                    choice = 0;
                } else {
                    cout << "Invalid input. Please enter 1 (yes) or 0 (no)." << endl;
                }
            }

            // Update the existing entry if user chose yes
            if (choice == 1) {
                existingEntry.setUser(entry.getUser());
                existingEntry.setPassword(entry.getPassword());
                cout << "Password entry for \"" << entry.getWebsite() << "\" has been updated." << endl;
            } else {
                cout << "Password entry for \"" << entry.getWebsite() << "\" remains unchanged." << endl;
            }
            return; 
        }
    }

    // If no duplicate was found, add the new entry
    passwordList.push_back(entry);
    cout << "Password entry for \"" << entry.getWebsite() << "\" added successfully." << endl;
}

/**
 * Generates a random password using letters, and optionally numbers/special characters,
 * depending on user preferences.
 */
std::string PasswordManager::generatePassword(int length, bool useSpecialChars, bool useNumbers) {
    const std::string letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const std::string numbers = "0123456789";
    const std::string specialChars = "!@#$%^&*()_+-=[]{}|;:',.<>?/";

    // Build the character pool based on user choices
    std::string pool = letters;
    if (useNumbers) pool += numbers;
    if (useSpecialChars) pool += specialChars;

    // Use current time as a seed for random generation
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::mt19937 generator(seed);
    std::uniform_int_distribution<size_t> distribution(0, pool.size() - 1);

    // Construct the password by choosing random characters from the pool
    std::string password;
    for (int i = 0; i < length; ++i) {
        password += pool[distribution(generator)];
    }
    return password;
}

/**
 * Searches for a password entry by website name and returns a pointer to it if found,
 * otherwise returns nullptr.
 */
PasswordEntry* PasswordManager::getPasswordEntry(const string& website) {
    for (auto& entry : passwordList) {
        if (entry.getWebsite() == website) {
            return &entry;
        }
    }
    return nullptr;
}

/**
 * Deletes the password entry for the specified website if it exists.
 */
void PasswordManager::deletePasswordEntry(const string& website) {
    // Remove entries that match the given website name
    auto it = std::remove_if(passwordList.begin(), passwordList.end(),
                             [&](const PasswordEntry& entry) {
                                 return entry.getWebsite() == website;
                             });

    if (it != passwordList.end()) {
        // Erase the removed entries from the vector
        passwordList.erase(it, passwordList.end());
        cout << "Password entry for \"" << website << "\" deleted successfully." << endl;
    } else {
        cout << "Cannot delete. No password exists for \"" << website << "\"." << endl;
    }
}

/**
 * Displays all password entries stored in the manager.
 */
void PasswordManager::viewPasswords() const {
    if (passwordList.empty()) {
        cout << "No password entries stored." << endl;
        return;
    }

    // Print each entry's website, username, and password
    for (const auto& entry : passwordList) {
        cout << "Website: " << entry.getWebsite()
             << ", Username: " << entry.getUser()
             << ", Password: " << entry.getPassword() << endl;
    }
}

/**
 * Saves all password entries to a file, encrypting their passwords using XOR.
 * This ensures that passwords are not stored in plain text.
 */
void PasswordManager::saveFile(const string& filename) const {
    ofstream outFile(filename);
    if (!outFile) {
        cerr << "Error opening file for writing: " << filename << endl;
        return;
    }

    char encryptionKey = 'K'; // XOR key
    for (const auto& entry : passwordList) {
        outFile << entry.getWebsite() << " "
                << entry.getUser() << " "
                << xorEncryptDecrypt(entry.getPassword(), encryptionKey) << endl; // Encrypt before saving
    }
    outFile.close();
}

/**
 * Loads password entries from a file, decrypting them as they are read.
 */
void PasswordManager::loadFile(const string& filename) {
    ifstream inFile(filename);
    if (!inFile) {
        cerr << "Error opening file for reading: " << filename << endl;
        return;
    }

    char encryptionKey = 'K'; // XOR key
    string website, username, password;

    // Read entries line by line, decrypting passwords
    while (inFile >> website >> username >> password) {
        password = xorEncryptDecrypt(password, encryptionKey);
        passwordList.emplace_back(username, password, website);
    }
    inFile.close();
}
