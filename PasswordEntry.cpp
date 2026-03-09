#include "PasswordEntry.h"

/**
 * Constructs a PasswordEntry with the given details.
 */
PasswordEntry::PasswordEntry(const std::string& username, const std::string& password, const std::string& website)
    : username(username), password(password), website(website) {}

/**
 * Retrieves the username.
 */
std::string PasswordEntry::getUser() const {
    return username;
}

/**
 * Retrieves the password.
 */
std::string PasswordEntry::getPassword() const {
    return password;
}

/**
 * Retrieves the website name.
 */
std::string PasswordEntry::getWebsite() const {
    return website;
}

/**
 * Sets the username.
 */
void PasswordEntry::setUser(const std::string& username) {
    this->username = username;
}

/**
 * Sets the password.
 */
void PasswordEntry::setPassword(const std::string& password) {
    this->password = password;
}

/**
 * Sets the website name.
 */
void PasswordEntry::setWebsite(const std::string& website) {
    this->website = website;
}
