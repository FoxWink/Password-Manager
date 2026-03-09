#ifndef PASSWORDMANAGER_H
#define PASSWORDMANAGER_H

#include "PasswordEntry.h"
#include <string>
#include <vector>


/**
 * @brief Manages a collection of password entries, providing functionality
 * for adding, retrieving, deleting, saving, and loading entries.
 */
class PasswordManager {
private:
    std::vector<PasswordEntry> passwordList; ///< Stores all password entries

public:
    /**
     * @brief Adds a new password entry to the manager, with an option to update if the entry exists.
     * 
     * @param entry The password entry to add or update.
     */
    void addPasswordEntry(const PasswordEntry& entry);

    /**
     * @brief Generates a random password based on user preferences.
     * 
     * @param length The desired length of the password.
     * @param useSpecialChars Whether to include special characters.
     * @param useNumbers Whether to include numbers.
     * @return std::string The generated password.
     */
    std::string generatePassword(int length, bool useSpecialChars, bool useNumbers);

    /**
     * @brief Retrieves a password entry for a specific website.
     * 
     * @param website The website name to search for.
     * @return PasswordEntry* Pointer to the matching entry or nullptr if not found.
     */
    PasswordEntry* getPasswordEntry(const std::string& website);

    /**
     * @brief Deletes a password entry for a specific website.
     * 
     * @param website The website name to delete.
     */
    void deletePasswordEntry(const std::string& website);

    /**
     * @brief Displays all stored password entries.
     */
    void viewPasswords() const;

    /**
     * @brief Saves all password entries to a file, encrypting passwords.
     * 
     * @param filename The name of the file to save to.
     */
    void saveFile(const std::string& filename) const;

    /**
     * @brief Loads password entries from a file, decrypting passwords.
     * 
     * @param filename The name of the file to load from.
     */
    void loadFile(const std::string& filename);
};

/**
 * @brief Encrypts or decrypts a string using XOR encryption with a given key.
 * 
 * @param input The string to process.
 * @param key The key to use for XOR encryption.
 * @return std::string The processed string.
 */
std::string xorEncryptDecrypt(const std::string& input, char key);

#endif // PASSWORDMANAGER_H
