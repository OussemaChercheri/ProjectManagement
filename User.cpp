#include "User.h"
#include <sstream>
#include <algorithm>

using namespace std;

// User class implementation
User::User() : username(""), password(""), userType("") {}

User::User(const string& username, const string& password, const string& userType)
    : username(username), password(password), userType(userType) {}

string User::getUsername() const { return username; }
string User::getPassword() const { return password; }
string User::getUserType() const { return userType; }

void User::setUsername(const string& username) { this->username = username; }
void User::setPassword(const string& password) { this->password = password; }

string User::toString() const {
    return username + "|" + password + "|" + userType;
}

void User::fromString(const string& data) {
    stringstream ss(data);
    getline(ss, username, '|');
    getline(ss, password, '|');
    getline(ss, userType, '|');
}

// Employee class implementation
Employee::Employee() : User("", "", "employee") {}

Employee::Employee(const string& username, const string& password, const string& name,
                   const string& ville, const string& address)
    : User(username, password, "employee"), name(name), ville(ville), address(address) {}

string Employee::getName() const { return name; }
string Employee::getVille() const { return ville; }
string Employee::getAddress() const { return address; }
vector<int> Employee::getAssignedTaskIds() const { return assignedTaskIds; }

void Employee::setName(const string& name) { this->name = name; }
void Employee::setVille(const string& ville) { this->ville = ville; }
void Employee::setAddress(const string& address) { this->address = address; }

void Employee::addTaskId(int taskId) {
    if (find(assignedTaskIds.begin(), assignedTaskIds.end(), taskId) == assignedTaskIds.end()) {
        assignedTaskIds.push_back(taskId);
    }
}

void Employee::removeTaskId(int taskId) {
    assignedTaskIds.erase(remove(assignedTaskIds.begin(), assignedTaskIds.end(), taskId),
                         assignedTaskIds.end());
}

string Employee::toString() const {
    stringstream ss;
    ss << username << "|" << password << "|" << userType << "|" << name << "|"
       << ville << "|" << address << "|";

    for (size_t i = 0; i < assignedTaskIds.size(); i++) {
        ss << assignedTaskIds[i];
        if (i < assignedTaskIds.size() - 1) ss << ",";
    }

    return ss.str();
}

void Employee::fromString(const string& data) {
    stringstream ss(data);
    string taskIdsStr;

    getline(ss, username, '|');
    getline(ss, password, '|');
    getline(ss, userType, '|');
    getline(ss, name, '|');
    getline(ss, ville, '|');
    getline(ss, address, '|');
    getline(ss, taskIdsStr, '|');

    assignedTaskIds.clear();
    if (!taskIdsStr.empty()) {
        stringstream taskSs(taskIdsStr);
        string taskId;
        while (getline(taskSs, taskId, ',')) {
            if (!taskId.empty()) {
                assignedTaskIds.push_back(stoi(taskId));
            }
        }
    }
}

// Admin class implementation
Admin::Admin() : User("", "", "admin") {}

Admin::Admin(const string& username, const string& password)
    : User(username, password, "admin") {}

string Admin::toString() const {
    return User::toString();
}

void Admin::fromString(const string& data) {
    User::fromString(data);
}
