#ifndef PROJECT_H
#define PROJECT_H

#include <string>
#include <vector>
#include "Task.h"

using namespace std;

enum class ProjectStatus {
    NOT_STARTED,
    DOING,
    COMPLETED
};

class Project {
private:
    int id;
    string name;
    string description;
    ProjectStatus status;
    vector<Task> tasks;

public:
    Project();
    Project(int id, const string& name, const string& description);

    int getId() const;
    string getName() const;
    string getDescription() const;
    ProjectStatus getStatus() const;
    vector<Task> getTasks() const;

    void setId(int id);
    void setName(const string& name);
    void setDescription(const string& description);
    void setStatus(ProjectStatus status);

    void addTask(const Task& task);
    void removeTask(int taskId);
    Task* getTaskById(int taskId);

    bool canUpdate() const; // Can't update if status is DOING
    string getStatusString() const;

    string toString() const;
    void fromString(const string& data);

    static string statusToString(ProjectStatus status);
    static ProjectStatus stringToStatus(const string& statusStr);
};

#endif
