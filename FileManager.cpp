#include "FileManager.h"
#include <fstream>
#include <iostream>

using namespace std;

const string FileManager::USERS_FILE = "users.txt";
const string FileManager::PROJECTS_FILE = "projects.txt";
const string FileManager::TASKS_FILE = "tasks.txt";
const string FileManager::SUBTASKS_FILE = "subtasks.txt";

bool FileManager::saveUsers(const vector<User*>& users) {
    ofstream file(USERS_FILE);
    if (!file.is_open()) {
        return false;
    }

    for (const auto& user : users) {
        file << user->toString() << endl;
    }

    file.close();
    return true;
}

vector<User*> FileManager::loadUsers() {
    vector<User*> users;
    ifstream file(USERS_FILE);

    if (!file.is_open()) {
        return users;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        // Determine user type by counting pipes and checking content
        size_t pipeCount = 0;
        for (char c : line) {
            if (c == '|') pipeCount++;
        }

        // Admin has 2 pipes: username|password|admin
        // Employee has 6+ pipes: username|password|employee|name|ville|address|taskids
        if (pipeCount >= 2) {
            // Find the user type (third field)
            size_t firstPipe = line.find('|');
            size_t secondPipe = line.find('|', firstPipe + 1);
            if (firstPipe != string::npos && secondPipe != string::npos) {
                string remaining = line.substr(secondPipe + 1);
                size_t thirdPipe = remaining.find('|');
                string userType;
                if (thirdPipe != string::npos) {
                    userType = remaining.substr(0, thirdPipe);
                } else {
                    userType = remaining;
                }

                if (userType == "admin") {
                    Admin* admin = new Admin();
                    admin->fromString(line);
                    users.push_back(admin);
                } else if (userType == "employee") {
                    Employee* employee = new Employee();
                    employee->fromString(line);
                    users.push_back(employee);
                }
            }
        }
    }

    file.close();
    return users;
}

bool FileManager::saveProjects(const vector<Project>& projects) {
    ofstream file(PROJECTS_FILE);
    if (!file.is_open()) {
        return false;
    }

    for (const auto& project : projects) {
        file << project.toString() << endl;
    }

    file.close();
    return true;
}

vector<Project> FileManager::loadProjects() {
    vector<Project> projects;
    ifstream file(PROJECTS_FILE);

    if (!file.is_open()) {
        return projects;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        Project project;
        project.fromString(line);
        projects.push_back(project);
    }

    file.close();
    return projects;
}

bool FileManager::saveTasks(const vector<Task>& tasks) {
    ofstream file(TASKS_FILE);
    if (!file.is_open()) {
        return false;
    }

    for (const auto& task : tasks) {
        file << task.toString() << endl;
    }

    file.close();
    return true;
}

vector<Task> FileManager::loadTasks() {
    vector<Task> tasks;
    ifstream file(TASKS_FILE);

    if (!file.is_open()) {
        return tasks;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        Task task;
        task.fromString(line);
        tasks.push_back(task);
    }

    file.close();
    return tasks;
}

bool FileManager::saveSubtasks(const vector<Subtask>& subtasks) {
    ofstream file(SUBTASKS_FILE);
    if (!file.is_open()) {
        return false;
    }

    for (const auto& subtask : subtasks) {
        file << subtask.toString() << endl;
    }

    file.close();
    return true;
}

vector<Subtask> FileManager::loadSubtasks() {
    vector<Subtask> subtasks;
    ifstream file(SUBTASKS_FILE);

    if (!file.is_open()) {
        return subtasks;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        Subtask subtask;
        subtask.fromString(line);
        subtasks.push_back(subtask);
    }

    file.close();
    return subtasks;
}

bool FileManager::fileExists(const string& filename) {
    ifstream file(filename);
    return file.good();
}

bool FileManager::createEmptyFile(const string& filename) {
    ofstream file(filename);
    if (file.is_open()) {
        file.close();
        return true;
    }
    return false;
}
