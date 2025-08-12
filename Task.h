#ifndef TASK_H
#define TASK_H

#include <string>
#include <vector>
#include "Subtask.h"

using namespace std;

enum class TaskStatus {
    NOT_STARTED,
    IN_PROGRESS,
    COMPLETED
};

class Task {
private:
    int id;
    string name;
    string description;
    TaskStatus status;
    int previousTaskId;  // -1 if no previous task
    int projectId;  // Parent project ID
    vector<string> assignedEmployees; // Usernames of assigned employees
    vector<Subtask> subtasks;

public:
    Task();
    Task(int id, const string& name, const string& description, int projectId);

    int getId() const;
    string getName() const;
    string getDescription() const;
    TaskStatus getStatus() const;
    int getPreviousTaskId() const;
    int getProjectId() const;
    vector<string> getAssignedEmployees() const;
    vector<Subtask> getSubtasks() const;

    void setId(int id);
    void setName(const string& name);
    void setDescription(const string& description);
    void setStatus(TaskStatus status);
    void setPreviousTaskId(int previousId);
    void setProjectId(int projectId);

    void addEmployee(const string& username);
    void removeEmployee(const string& username);
    bool isAssignedToEmployee(const string& username) const;

    void addSubtask(const Subtask& subtask);
    void removeSubtask(int subtaskId);
    Subtask* getSubtaskById(int subtaskId);

    string getStatusString() const;
    bool canStart() const; // Check if previous task is completed

    string toString() const;
    void fromString(const string& data);

    static string statusToString(TaskStatus status);
    static TaskStatus stringToStatus(const string& statusStr);
};

#endif
