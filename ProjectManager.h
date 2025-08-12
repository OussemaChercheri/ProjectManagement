#ifndef PROJECTMANAGER_H
#define PROJECTMANAGER_H

#include <vector>
#include "Project.h"
#include "Task.h"
#include "Subtask.h"
#include "AuthManager.h"

using namespace std;

class ProjectManager {
private:
    vector<Project> projects;
    vector<Task> tasks;
    vector<Subtask> subtasks;
    AuthManager* authManager;
    int nextProjectId;
    int nextTaskId;
    int nextSubtaskId;

public:
    ProjectManager(AuthManager* authManager);

    bool loadData();
    bool saveData();

    // Project management
    bool addProject(const string& name, const string& description);
    bool updateProject(int projectId, const string& name, const string& description);
    bool deleteProject(int projectId);
    bool setProjectStatus(int projectId, ProjectStatus status);
    Project* getProjectById(int projectId);
    vector<Project> getAllProjects() const;
    void displayProject(const Project& project) const;
    void displayAllProjects() const;

    // Task management
    bool addTask(int projectId, const string& name, const string& description);
    bool addRelatedTask(int projectId, const string& name, const string& description, int previousTaskId);
    bool updateTask(int taskId, const string& name, const string& description);
    bool deleteTask(int taskId);
    bool setTaskStatus(int taskId, TaskStatus status);
    bool assignTaskToEmployee(int taskId, const string& username);
    bool unassignTaskFromEmployee(int taskId, const string& username);
    Task* getTaskById(int taskId);
    const Task* getTaskById(int taskId) const;
    vector<Task> getTasksByProject(int projectId) const;
    vector<Task> getTasksByEmployee(const string& username) const;
    bool canTaskStart(int taskId) const;

    // Subtask management
    bool addSubtask(int taskId, const string& name, const string& description);
    bool addRelatedSubtask(int taskId, const string& name, const string& description, int previousSubtaskId);
    bool updateSubtask(int subtaskId, const string& name, const string& description);
    bool deleteSubtask(int subtaskId);
    bool setSubtaskStatus(int subtaskId, SubtaskStatus status);
    Subtask* getSubtaskById(int subtaskId);
    const Subtask* getSubtaskById(int subtaskId) const;
    vector<Subtask> getSubtasksByTask(int taskId) const;
    bool canSubtaskStart(int subtaskId) const;

    // Display functions
    void displayTask(const Task& task) const;
    void displayTasksForEmployee(const string& username) const;
    void displaySubtask(const Subtask& subtask) const;

    // Utility functions
    void updateTasksInProject(int projectId);
    void updateSubtasksInTask(int taskId);
    int generateProjectId();
    int generateTaskId();
    int generateSubtaskId();
};

#endif
