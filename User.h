#ifndef USER_H
#define USER_H

#include <string>
#include <vector>

using namespace std;

class User {
protected:
    string username;
    string password;
    string userType;

public:
    User();
    User(const string& username, const string& password, const string& userType);

    string getUsername() const;
    string getPassword() const;
    string getUserType() const;

    void setUsername(const string& username);
    void setPassword(const string& password);

    virtual string toString() const;
    virtual void fromString(const string& data);
};

class Employee : public User {
private:
    string name;
    string ville;
    string address;
    vector<int> assignedTaskIds;

public:
    Employee();
    Employee(const string& username, const string& password, const string& name,
             const string& ville, const string& address);

    string getName() const;
    string getVille() const;
    string getAddress() const;
    vector<int> getAssignedTaskIds() const;

    void setName(const string& name);
    void setVille(const string& ville);
    void setAddress(const string& address);
    void addTaskId(int taskId);
    void removeTaskId(int taskId);

    string toString() const override;
    void fromString(const string& data) override;
};

class Admin : public User {
public:
    Admin();
    Admin(const string& username, const string& password);

    string toString() const override;
    void fromString(const string& data) override;
};

#endif
