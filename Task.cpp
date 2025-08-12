#include "Task.h"
#include <sstream>
#include <algorithm>

using namespace std;

Task::Task() : id(0), name(""), description(""), status(TaskStatus::NOT_STARTED),
               previousTaskId(-1), projectId(0) {}

Task::Task(int id, const string& name, const string& description, int projectId)
    : id(id), name(name), description(description), status(TaskStatus::NOT_STARTED),
      previousTaskId(-1), projectId(projectId) {}

int Task::getId() const { return id; }
string Task::getName() const { return name; }
string Task::getDescription() const { return description; }
TaskStatus Task::getStatus() const { return status; }
int Task::getPreviousTaskId() const { return previousTaskId; }
int Task::getProjectId() const { return projectId; }
vector<string> Task::getAssignedEmployees() const { return assignedEmployees; }
vector<Subtask> Task::getSubtasks() const { return subtasks; }

void Task::setId(int id) { this->id = id; }
void Task::setName(const string& name) { this->name = name; }
void Task::setDescription(const string& description) { this->description = description; }
void Task::setStatus(TaskStatus status) { this->status = status; }
void Task::setPreviousTaskId(int previousId) { this->previousTaskId = previousId; }
void Task::setProjectId(int projectId) { this->projectId = projectId; }

void Task::addEmployee(const string& username) {
    if (find(assignedEmployees.begin(), assignedEmployees.end(), username) == assignedEmployees.end()) {
        assignedEmployees.push_back(username);
    }
}

void Task::removeEmployee(const string& username) {
    assignedEmployees.erase(remove(assignedEmployees.begin(), assignedEmployees.end(), username),
                           assignedEmployees.end());
}

bool Task::isAssignedToEmployee(const string& username) const {
    return find(assignedEmployees.begin(), assignedEmployees.end(), username) != assignedEmployees.end();
}

void Task::addSubtask(const Subtask& subtask) {
    subtasks.push_back(subtask);
}

void Task::removeSubtask(int subtaskId) {
    subtasks.erase(remove_if(subtasks.begin(), subtasks.end(),
                   [subtaskId](const Subtask& st) { return st.getId() == subtaskId; }),
                   subtasks.end());
}

Subtask* Task::getSubtaskById(int subtaskId) {
    for (auto& subtask : subtasks) {
        if (subtask.getId() == subtaskId) {
            return &subtask;
        }
    }
    return nullptr;
}

string Task::getStatusString() const {
    return statusToString(status);
}

bool Task::canStart() const {
    return previousTaskId == -1; // This will be checked by ProjectManager
}

string Task::toString() const {
    stringstream ss;
    ss << id << "|" << name << "|" << description << "|" << statusToString(status)
       << "|" << previousTaskId << "|" << projectId << "|";

    // Add assigned employees
    for (size_t i = 0; i < assignedEmployees.size(); i++) {
        ss << assignedEmployees[i];
        if (i < assignedEmployees.size() - 1) ss << ",";
    }
    ss << "|";

    // Add subtasks count (subtasks will be stored separately)
    ss << subtasks.size();

    return ss.str();
}

void Task::fromString(const string& data) {
    stringstream ss(data);
    string statusStr, prevIdStr, projectIdStr, employeesStr, subtaskCountStr;

    ss >> id;
    ss.ignore(); // ignore |
    getline(ss, name, '|');
    getline(ss, description, '|');
    getline(ss, statusStr, '|');
    getline(ss, prevIdStr, '|');
    getline(ss, projectIdStr, '|');
    getline(ss, employeesStr, '|');
    getline(ss, subtaskCountStr);

    status = stringToStatus(statusStr);
    previousTaskId = stoi(prevIdStr);
    projectId = stoi(projectIdStr);

    // Parse assigned employees
    assignedEmployees.clear();
    if (!employeesStr.empty() && employeesStr != "") {
        stringstream empSs(employeesStr);
        string employee;
        while (getline(empSs, employee, ',')) {
            if (!employee.empty()) {
                assignedEmployees.push_back(employee);
            }
        }
    }
}

string Task::statusToString(TaskStatus status) {
    switch (status) {
        case TaskStatus::NOT_STARTED: return "NOT_STARTED";
        case TaskStatus::IN_PROGRESS: return "IN_PROGRESS";
        case TaskStatus::COMPLETED: return "COMPLETED";
        default: return "NOT_STARTED";
    }
}

TaskStatus Task::stringToStatus(const string& statusStr) {
    if (statusStr == "NOT_STARTED") return TaskStatus::NOT_STARTED;
    if (statusStr == "IN_PROGRESS") return TaskStatus::IN_PROGRESS;
    if (statusStr == "COMPLETED") return TaskStatus::COMPLETED;
    return TaskStatus::NOT_STARTED;
}
