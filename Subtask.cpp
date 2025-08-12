#include "Subtask.h"
#include <sstream>

using namespace std;

Subtask::Subtask() : id(0), name(""), description(""), status(SubtaskStatus::NOT_STARTED),
                     previousSubtaskId(-1), taskId(0) {}

Subtask::Subtask(int id, const string& name, const string& description, int taskId)
    : id(id), name(name), description(description), status(SubtaskStatus::NOT_STARTED),
      previousSubtaskId(-1), taskId(taskId) {}

int Subtask::getId() const { return id; }
string Subtask::getName() const { return name; }
string Subtask::getDescription() const { return description; }
SubtaskStatus Subtask::getStatus() const { return status; }
int Subtask::getPreviousSubtaskId() const { return previousSubtaskId; }
int Subtask::getTaskId() const { return taskId; }

void Subtask::setId(int id) { this->id = id; }
void Subtask::setName(const string& name) { this->name = name; }
void Subtask::setDescription(const string& description) { this->description = description; }
void Subtask::setStatus(SubtaskStatus status) { this->status = status; }
void Subtask::setPreviousSubtaskId(int previousId) { this->previousSubtaskId = previousId; }
void Subtask::setTaskId(int taskId) { this->taskId = taskId; }

string Subtask::getStatusString() const {
    return statusToString(status);
}

bool Subtask::canStart() const {
    return previousSubtaskId == -1; // This will be checked by TaskManager
}

string Subtask::toString() const {
    stringstream ss;
    ss << id << "|" << name << "|" << description << "|" << statusToString(status)
       << "|" << previousSubtaskId << "|" << taskId;
    return ss.str();
}

void Subtask::fromString(const string& data) {
    stringstream ss(data);
    string statusStr, prevIdStr, taskIdStr;

    ss >> id;
    ss.ignore(); // ignore |
    getline(ss, name, '|');
    getline(ss, description, '|');
    getline(ss, statusStr, '|');
    getline(ss, prevIdStr, '|');
    getline(ss, taskIdStr);

    status = stringToStatus(statusStr);
    previousSubtaskId = stoi(prevIdStr);
    taskId = stoi(taskIdStr);
}

string Subtask::statusToString(SubtaskStatus status) {
    switch (status) {
        case SubtaskStatus::NOT_STARTED: return "NOT_STARTED";
        case SubtaskStatus::IN_PROGRESS: return "IN_PROGRESS";
        case SubtaskStatus::COMPLETED: return "COMPLETED";
        default: return "NOT_STARTED";
    }
}

SubtaskStatus Subtask::stringToStatus(const string& statusStr) {
    if (statusStr == "NOT_STARTED") return SubtaskStatus::NOT_STARTED;
    if (statusStr == "IN_PROGRESS") return SubtaskStatus::IN_PROGRESS;
    if (statusStr == "COMPLETED") return SubtaskStatus::COMPLETED;
    return SubtaskStatus::NOT_STARTED;
}
