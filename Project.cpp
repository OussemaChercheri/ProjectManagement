
#include "Project.h"
#include <sstream>
#include <algorithm>

using namespace std;

Project::Project() : id(0), name(""), description(""), status(ProjectStatus::NOT_STARTED) {}

Project::Project(int id, const string& name, const string& description)
    : id(id), name(name), description(description), status(ProjectStatus::NOT_STARTED) {}

int Project::getId() const { return id; }
string Project::getName() const { return name; }
string Project::getDescription() const { return description; }
ProjectStatus Project::getStatus() const { return status; }
vector<Task> Project::getTasks() const { return tasks; }

void Project::setId(int id) { this->id = id; }
void Project::setName(const string& name) { this->name = name; }
void Project::setDescription(const string& description) { this->description = description; }
void Project::setStatus(ProjectStatus status) { this->status = status; }

void Project::addTask(const Task& task) {
    tasks.push_back(task);
}

void Project::removeTask(int taskId) {
    tasks.erase(remove_if(tasks.begin(), tasks.end(),
               [taskId](const Task& t) { return t.getId() == taskId; }),
               tasks.end());
}

Task* Project::getTaskById(int taskId) {
    for (auto& task : tasks) {
        if (task.getId() == taskId) {
            return &task;
        }
    }
    return nullptr;
}

bool Project::canUpdate() const {
    return status != ProjectStatus::DOING;
}

string Project::getStatusString() const {
    return statusToString(status);
}

string Project::toString() const {
    stringstream ss;
    ss << id << "|" << name << "|" << description << "|" << statusToString(status) << "|" << tasks.size();
    return ss.str();
}

void Project::fromString(const string& data) {
    stringstream ss(data);
    string statusStr, taskCountStr;

    ss >> id;
    ss.ignore(); // ignore |
    getline(ss, name, '|');
    getline(ss, description, '|');
    getline(ss, statusStr, '|');
    getline(ss, taskCountStr);

    status = stringToStatus(statusStr);
}

string Project::statusToString(ProjectStatus status) {
    switch (status) {
        case ProjectStatus::NOT_STARTED: return "NOT_STARTED";
        case ProjectStatus::DOING: return "DOING";
        case ProjectStatus::COMPLETED: return "COMPLETED";
        default: return "NOT_STARTED";
    }
}

ProjectStatus Project::stringToStatus(const string& statusStr) {
    if (statusStr == "NOT_STARTED") return ProjectStatus::NOT_STARTED;
    if (statusStr == "DOING") return ProjectStatus::DOING;
    if (statusStr == "COMPLETED") return ProjectStatus::COMPLETED;
    return ProjectStatus::NOT_STARTED;
}
