#ifndef PASSWORDENTRY_H
#define PASSWORDENTRY_H

#include <string>

/**
 * @brief Represents a single password entry, including the website,
 * username, and password.
 */
class PasswordEntry {
private:
    std::string username; 
    std::string password; 
    std::string website; 
public:
    /**
     * @brief Constructs a PasswordEntry with the given details.
     * 
     * @param username The username for the account.
     * @param password The password for the account.
     * @param website The website or application name.
     */
    PasswordEntry(const std::string& username, const std::string& password, const std::string& website);

    /**
     * @brief Retrieves the username.
     * 
     * @return std::string The username.
     */
    std::string getUser() const;

    /**
     * @brief Retrieves the password.
     * 
     * @return std::string The password.
     */
    std::string getPassword() const;

    /**
     * @brief Retrieves the website name.
     * 
     * @return std::string The website name.
     */
    std::string getWebsite() const;

    /**
     * @brief Sets the username.
     * 
     * @param username The new username.
     */
    void setUser(const std::string& username);

    /**
     * @brief Sets the password.
     * 
     * @param password The new password.
     */
    void setPassword(const std::string& password);

    /**
     * @brief Sets the website name.
     * 
     * @param website The new website name.
     */
    void setWebsite(const std::string& website);
};

#endif // PASSWORDENTRY_H
