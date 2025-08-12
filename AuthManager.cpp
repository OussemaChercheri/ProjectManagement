#include "AuthManager.h"
#include "FileManager.h"
#include <algorithm>
#include <iostream>

using namespace std;

AuthManager::AuthManager() : currentUser(nullptr) {
    loadUsers();
    if (users.empty()) {
        initializeDefaultAdmin();
    }
}

AuthManager::~AuthManager() {
    for (auto user : users) {
        delete user;
    }
}

bool AuthManager::loadUsers() {
    // Clear existing users
    for (auto user : users) {
        delete user;
    }
    users.clear();

    users = FileManager::loadUsers();
    return true;
}

bool AuthManager::saveUsers() {
    return FileManager::saveUsers(users);
}

User* AuthManager::login(const string& username, const string& password) {
    for (auto user : users) {
        if (user->getUsername() == username && user->getPassword() == password) {
            currentUser = user;
            return user;
        }
    }
    return nullptr;
}

void AuthManager::logout() {
    currentUser = nullptr;
}

User* AuthManager::getCurrentUser() const {
    return currentUser;
}

bool AuthManager::isLoggedIn() const {
    return currentUser != nullptr;
}

bool AuthManager::isAdmin() const {
    return currentUser != nullptr && currentUser->getUserType() == "admin";
}

bool AuthManager::isEmployee() const {
    return currentUser != nullptr && currentUser->getUserType() == "employee";
}

bool AuthManager::addEmployee(const string& username, const string& password,
                             const string& name, const string& ville, const string& address) {
    if (userExists(username)) {
        return false;
    }

    Employee* employee = new Employee(username, password, name, ville, address);
    users.push_back(employee);
    saveUsers();
    return true;
}

bool AuthManager::addAdmin(const string& username, const string& password) {
    if (userExists(username)) {
        return false;
    }

    Admin* admin = new Admin(username, password);
    users.push_back(admin);
    saveUsers();
    return true;
}

bool AuthManager::removeUser(const string& username) {
    auto it = find_if(users.begin(), users.end(),
                     [username](User* user) { return user->getUsername() == username; });

    if (it != users.end()) {
        delete *it;
        users.erase(it);
        saveUsers();
        return true;
    }
    return false;
}

vector<Employee*> AuthManager::getAllEmployees() const {
    vector<Employee*> employees;
    for (auto user : users) {
        if (user->getUserType() == "employee") {
            employees.push_back(static_cast<Employee*>(user));
        }
    }
    return employees;
}

Employee* AuthManager::getEmployeeByUsername(const string& username) const {
    for (auto user : users) {
        if (user->getUserType() == "employee" && user->getUsername() == username) {
            return static_cast<Employee*>(user);
        }
    }
    return nullptr;
}

bool AuthManager::userExists(const string& username) const {
    return find_if(users.begin(), users.end(),
                  [username](User* user) { return user->getUsername() == username; }) != users.end();
}

void AuthManager::initializeDefaultAdmin() {
    Admin* defaultAdmin = new Admin("admin", "admin123");
    users.push_back(defaultAdmin);
    saveUsers();
    cout << "Default admin created: username='admin', password='admin123'" << endl;
}
