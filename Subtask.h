#ifndef SUBTASK_H
#define SUBTASK_H

#include <string>

using namespace std;

enum class SubtaskStatus {
    NOT_STARTED,
    IN_PROGRESS,
    COMPLETED
};

class Subtask {
private:
    int id;
    string name;
    string description;
    SubtaskStatus status;
    int previousSubtaskId;  // -1 if no previous subtask
    int taskId;  // Parent task ID

public:
    Subtask();
    Subtask(int id, const string& name, const string& description, int taskId);

    int getId() const;
    string getName() const;
    string getDescription() const;
    SubtaskStatus getStatus() const;
    int getPreviousSubtaskId() const;
    int getTaskId() const;

    void setId(int id);
    void setName(const string& name);
    void setDescription(const string& description);
    void setStatus(SubtaskStatus status);
    void setPreviousSubtaskId(int previousId);
    void setTaskId(int taskId);

    string getStatusString() const;
    bool canStart() const; // Check if previous subtask is completed

    string toString() const;
    void fromString(const string& data);

    static string statusToString(SubtaskStatus status);
    static SubtaskStatus stringToStatus(const string& statusStr);
};

#endif
