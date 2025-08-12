#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <vector>
#include <string>
#include "User.h"
#include "Project.h"
#include "Task.h"
#include "Subtask.h"

using namespace std;

class FileManager {
private:
    static const string USERS_FILE;
    static const string PROJECTS_FILE;
    static const string TASKS_FILE;
    static const string SUBTASKS_FILE;

public:
    // User management
    static bool saveUsers(const vector<User*>& users);
    static vector<User*> loadUsers();

    // Project management
    static bool saveProjects(const vector<Project>& projects);
    static vector<Project> loadProjects();

    // Task management
    static bool saveTasks(const vector<Task>& tasks);
    static vector<Task> loadTasks();

    // Subtask management
    static bool saveSubtasks(const vector<Subtask>& subtasks);
    static vector<Subtask> loadSubtasks();

    // Utility functions
    static bool fileExists(const string& filename);
    static bool createEmptyFile(const string& filename);
};

#endif
