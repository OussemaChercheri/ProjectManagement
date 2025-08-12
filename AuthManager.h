#ifndef AUTHMANAGER_H
#define AUTHMANAGER_H

#include <vector>
#include <string>
#include "User.h"

using namespace std;

class AuthManager {
private:
    vector<User*> users;
    User* currentUser;

public:
    AuthManager();
    ~AuthManager();

    bool loadUsers();
    bool saveUsers();

    // Authentication
    User* login(const string& username, const string& password);
    void logout();
    User* getCurrentUser() const;
    bool isLoggedIn() const;
    bool isAdmin() const;
    bool isEmployee() const;

    // User management (Admin only)
    bool addEmployee(const string& username, const string& password,
                    const string& name, const string& ville, const string& address);
    bool addAdmin(const string& username, const string& password);
    bool removeUser(const string& username);
    vector<Employee*> getAllEmployees() const;
    Employee* getEmployeeByUsername(const string& username) const;

    // Utility functions
    bool userExists(const string& username) const;
    void initializeDefaultAdmin();
};

#endif
