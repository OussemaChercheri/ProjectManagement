#include "ProjectManager.h"
#include "FileManager.h"
#include <iostream>
#include <algorithm>

using namespace std;

ProjectManager::ProjectManager(AuthManager* authManager)
    : authManager(authManager), nextProjectId(1), nextTaskId(1), nextSubtaskId(1) {
    loadData();
}

bool ProjectManager::loadData() {
    projects = FileManager::loadProjects();
    tasks = FileManager::loadTasks();
    subtasks = FileManager::loadSubtasks();

    // Update next IDs
    for (const auto& project : projects) {
        if (project.getId() >= nextProjectId) {
            nextProjectId = project.getId() + 1;
        }
    }

    for (const auto& task : tasks) {
        if (task.getId() >= nextTaskId) {
            nextTaskId = task.getId() + 1;
        }
    }

    for (const auto& subtask : subtasks) {
        if (subtask.getId() >= nextSubtaskId) {
            nextSubtaskId = subtask.getId() + 1;
        }
    }

    // Update relationships
    for (auto& project : projects) {
        updateTasksInProject(project.getId());
    }

    for (auto& task : tasks) {
        updateSubtasksInTask(task.getId());
    }

    return true;
}

bool ProjectManager::saveData() {
    return FileManager::saveProjects(projects) &&
           FileManager::saveTasks(tasks) &&
           FileManager::saveSubtasks(subtasks);
}

bool ProjectManager::addProject(const string& name, const string& description) {
    if (!authManager->isAdmin()) {
        return false;
    }

    Project project(generateProjectId(), name, description);
    projects.push_back(project);
    saveData();
    return true;
}

bool ProjectManager::updateProject(int projectId, const string& name, const string& description) {
    if (!authManager->isAdmin()) {
        return false;
    }

    Project* project = getProjectById(projectId);
    if (project && project->canUpdate()) {
        project->setName(name);
        project->setDescription(description);
        saveData();
        return true;
    }
    return false;
}

bool ProjectManager::deleteProject(int projectId) {
    if (!authManager->isAdmin()) {
        return false;
    }

    // Remove all tasks and subtasks associated with this project
    tasks.erase(remove_if(tasks.begin(), tasks.end(),
               [projectId](const Task& task) { return task.getProjectId() == projectId; }),
               tasks.end());

    subtasks.erase(remove_if(subtasks.begin(), subtasks.end(),
                  [this, projectId](const Subtask& subtask) {
                      Task* task = getTaskById(subtask.getTaskId());
                      return task && task->getProjectId() == projectId;
                  }), subtasks.end());

    // Remove the project
    projects.erase(remove_if(projects.begin(), projects.end(),
                  [projectId](const Project& project) { return project.getId() == projectId; }),
                  projects.end());

    saveData();
    return true;
}

bool ProjectManager::setProjectStatus(int projectId, ProjectStatus status) {
    if (!authManager->isAdmin()) {
        return false;
    }

    Project* project = getProjectById(projectId);
    if (project) {
        project->setStatus(status);
        saveData();
        return true;
    }
    return false;
}

Project* ProjectManager::getProjectById(int projectId) {
    for (auto& project : projects) {
        if (project.getId() == projectId) {
            return &project;
        }
    }
    return nullptr;
}

vector<Project> ProjectManager::getAllProjects() const {
    return projects;
}

void ProjectManager::displayProject(const Project& project) const {
    cout << "Project ID: " << project.getId() << endl;
    cout << "Name: " << project.getName() << endl;
    cout << "Description: " << project.getDescription() << endl;
    cout << "Status: " << project.getStatusString() << endl;

    vector<Task> projectTasks = getTasksByProject(project.getId());
    cout << "Tasks (" << projectTasks.size() << "):" << endl;

    for (const auto& task : projectTasks) {
        cout << "  - Task " << task.getId() << ": " << task.getName()
             << " [" << task.getStatusString() << "]" << endl;
    }
    cout << "-------------------" << endl;
}

void ProjectManager::displayAllProjects() const {
    if (projects.empty()) {
        cout << "No projects found." << endl;
        return;
    }

    for (const auto& project : projects) {
        displayProject(project);
    }
}

bool ProjectManager::addTask(int projectId, const string& name, const string& description) {
    if (!authManager->isAdmin()) {
        return false;
    }

    Project* project = getProjectById(projectId);
    if (!project) {
        return false;
    }

    Task task(generateTaskId(), name, description, projectId);
    tasks.push_back(task);
    saveData();
    return true;
}

bool ProjectManager::addRelatedTask(int projectId, const string& name,
                                   const string& description, int previousTaskId) {
    if (!authManager->isAdmin()) {
        return false;
    }

    Project* project = getProjectById(projectId);
    Task* prevTask = getTaskById(previousTaskId);

    if (!project || !prevTask || prevTask->getProjectId() != projectId) {
        return false;
    }

    Task task(generateTaskId(), name, description, projectId);
    task.setPreviousTaskId(previousTaskId);
    tasks.push_back(task);
    saveData();
    return true;
}

bool ProjectManager::updateTask(int taskId, const string& name, const string& description) {
    Task* task = getTaskById(taskId);
    if (!task) {
        return false;
    }

    // Admin can update any task, employee can only update their assigned tasks
    if (authManager->isAdmin() ||
        (authManager->isEmployee() && task->isAssignedToEmployee(authManager->getCurrentUser()->getUsername()))) {
        task->setName(name);
        task->setDescription(description);
        saveData();
        return true;
    }
    return false;
}

bool ProjectManager::deleteTask(int taskId) {
    if (!authManager->isAdmin()) {
        return false;
    }

    // Remove all subtasks associated with this task
    subtasks.erase(remove_if(subtasks.begin(), subtasks.end(),
                  [taskId](const Subtask& subtask) { return subtask.getTaskId() == taskId; }),
                  subtasks.end());

    // Remove the task
    tasks.erase(remove_if(tasks.begin(), tasks.end(),
               [taskId](const Task& task) { return task.getId() == taskId; }),
               tasks.end());

    saveData();
    return true;
}

bool ProjectManager::setTaskStatus(int taskId, TaskStatus status) {
    Task* task = getTaskById(taskId);
    if (!task) {
        return false;
    }

    // Check if task can start
    if (status == TaskStatus::IN_PROGRESS && !canTaskStart(taskId)) {
        cout << "Cannot start task: previous task not completed." << endl;
        return false;
    }

    // Admin can update any task, employee can only update their assigned tasks
    if (authManager->isAdmin() ||
        (authManager->isEmployee() && task->isAssignedToEmployee(authManager->getCurrentUser()->getUsername()))) {
        task->setStatus(status);
        saveData();
        return true;
    }
    return false;
}

bool ProjectManager::assignTaskToEmployee(int taskId, const string& username) {
    if (!authManager->isAdmin()) {
        return false;
    }

    Task* task = getTaskById(taskId);
    Employee* employee = authManager->getEmployeeByUsername(username);

    if (task && employee) {
        task->addEmployee(username);
        employee->addTaskId(taskId);
        saveData();
        authManager->saveUsers();
        return true;
    }
    return false;
}

bool ProjectManager::unassignTaskFromEmployee(int taskId, const string& username) {
    if (!authManager->isAdmin()) {
        return false;
    }

    Task* task = getTaskById(taskId);
    Employee* employee = authManager->getEmployeeByUsername(username);

    if (task && employee) {
        task->removeEmployee(username);
        employee->removeTaskId(taskId);
        saveData();
        authManager->saveUsers();
        return true;
    }
    return false;
}

Task* ProjectManager::getTaskById(int taskId) {
    for (auto& task : tasks) {
        if (task.getId() == taskId) {
            return &task;
        }
    }
    return nullptr;
}

const Task* ProjectManager::getTaskById(int taskId) const {
    for (const auto& task : tasks) {
        if (task.getId() == taskId) {
            return &task;
        }
    }
    return nullptr;
}

vector<Task> ProjectManager::getTasksByProject(int projectId) const {
    vector<Task> result;
    for (const auto& task : tasks) {
        if (task.getProjectId() == projectId) {
            result.push_back(task);
        }
    }
    return result;
}

vector<Task> ProjectManager::getTasksByEmployee(const string& username) const {
    vector<Task> result;
    for (const auto& task : tasks) {
        if (task.isAssignedToEmployee(username)) {
            result.push_back(task);
        }
    }
    return result;
}

bool ProjectManager::canTaskStart(int taskId) const {
    const Task* task = getTaskById(taskId);
    if (!task) return false;

    if (task->getPreviousTaskId() == -1) {
        return true; // No previous task
    }

    const Task* prevTask = getTaskById(task->getPreviousTaskId());
    return prevTask && prevTask->getStatus() == TaskStatus::COMPLETED;
}

// Subtask methods implementation
bool ProjectManager::addSubtask(int taskId, const string& name, const string& description) {
    if (!authManager->isAdmin()) {
        return false;
    }

    Task* task = getTaskById(taskId);
    if (!task) {
        return false;
    }

    Subtask subtask(generateSubtaskId(), name, description, taskId);
    subtasks.push_back(subtask);
    saveData();
    return true;
}

bool ProjectManager::addRelatedSubtask(int taskId, const string& name,
                                      const string& description, int previousSubtaskId) {
    if (!authManager->isAdmin()) {
        return false;
    }

    Task* task = getTaskById(taskId);
    Subtask* prevSubtask = getSubtaskById(previousSubtaskId);

    if (!task || !prevSubtask || prevSubtask->getTaskId() != taskId) {
        return false;
    }

    Subtask subtask(generateSubtaskId(), name, description, taskId);
    subtask.setPreviousSubtaskId(previousSubtaskId);
    subtasks.push_back(subtask);
    saveData();
    return true;
}

bool ProjectManager::updateSubtask(int subtaskId, const string& name, const string& description) {
    Subtask* subtask = getSubtaskById(subtaskId);
    if (!subtask) {
        return false;
    }

    Task* task = getTaskById(subtask->getTaskId());
    if (!task) {
        return false;
    }

    // Admin can update any subtask, employee can only update subtasks of their assigned tasks
    if (authManager->isAdmin() ||
        (authManager->isEmployee() && task->isAssignedToEmployee(authManager->getCurrentUser()->getUsername()))) {
        subtask->setName(name);
        subtask->setDescription(description);
        saveData();
        return true;
    }
    return false;
}

bool ProjectManager::deleteSubtask(int subtaskId) {
    if (!authManager->isAdmin()) {
        return false;
    }

    subtasks.erase(remove_if(subtasks.begin(), subtasks.end(),
                  [subtaskId](const Subtask& subtask) { return subtask.getId() == subtaskId; }),
                  subtasks.end());

    saveData();
    return true;
}

bool ProjectManager::setSubtaskStatus(int subtaskId, SubtaskStatus status) {
    Subtask* subtask = getSubtaskById(subtaskId);
    if (!subtask) {
        return false;
    }

    Task* task = getTaskById(subtask->getTaskId());
    if (!task) {
        return false;
    }

    // Check if subtask can start
    if (status == SubtaskStatus::IN_PROGRESS && !canSubtaskStart(subtaskId)) {
        cout << "Cannot start subtask: previous subtask not completed." << endl;
        return false;
    }

    // Admin can update any subtask, employee can only update subtasks of their assigned tasks
    if (authManager->isAdmin() ||
        (authManager->isEmployee() && task->isAssignedToEmployee(authManager->getCurrentUser()->getUsername()))) {
        subtask->setStatus(status);
        saveData();
        return true;
    }
    return false;
}

Subtask* ProjectManager::getSubtaskById(int subtaskId) {
    for (auto& subtask : subtasks) {
        if (subtask.getId() == subtaskId) {
            return &subtask;
        }
    }
    return nullptr;
}

const Subtask* ProjectManager::getSubtaskById(int subtaskId) const {
    for (const auto& subtask : subtasks) {
        if (subtask.getId() == subtaskId) {
            return &subtask;
        }
    }
    return nullptr;
}

vector<Subtask> ProjectManager::getSubtasksByTask(int taskId) const {
    vector<Subtask> result;
    for (const auto& subtask : subtasks) {
        if (subtask.getTaskId() == taskId) {
            result.push_back(subtask);
        }
    }
    return result;
}

bool ProjectManager::canSubtaskStart(int subtaskId) const {
    const Subtask* subtask = getSubtaskById(subtaskId);
    if (!subtask) return false;

    if (subtask->getPreviousSubtaskId() == -1) {
        return true; // No previous subtask
    }

    const Subtask* prevSubtask = getSubtaskById(subtask->getPreviousSubtaskId());
    return prevSubtask && prevSubtask->getStatus() == SubtaskStatus::COMPLETED;
}

void ProjectManager::displayTask(const Task& task) const {
    cout << "Task ID: " << task.getId() << endl;
    cout << "Name: " << task.getName() << endl;
    cout << "Description: " << task.getDescription() << endl;
    cout << "Status: " << task.getStatusString() << endl;
    cout << "Project ID: " << task.getProjectId() << endl;

    if (task.getPreviousTaskId() != -1) {
        cout << "Previous Task ID: " << task.getPreviousTaskId() << endl;
    }

    cout << "Assigned Employees: ";
    vector<string> employees = task.getAssignedEmployees();
    if (employees.empty()) {
        cout << "None";
    } else {
        for (size_t i = 0; i < employees.size(); i++) {
            cout << employees[i];
            if (i < employees.size() - 1) cout << ", ";
        }
    }
    cout << endl;

    vector<Subtask> taskSubtasks = getSubtasksByTask(task.getId());
    cout << "Subtasks (" << taskSubtasks.size() << "):" << endl;

    for (const auto& subtask : taskSubtasks) {
        cout << "  - Subtask " << subtask.getId() << ": " << subtask.getName()
             << " [" << subtask.getStatusString() << "]" << endl;
    }
    cout << "-------------------" << endl;
}

void ProjectManager::displayTasksForEmployee(const string& username) const {
    vector<Task> employeeTasks = getTasksByEmployee(username);

    if (employeeTasks.empty()) {
        cout << "No tasks assigned to " << username << endl;
        return;
    }

    cout << "Tasks assigned to " << username << ":" << endl;
    for (const auto& task : employeeTasks) {
        displayTask(task);
    }
}

void ProjectManager::displaySubtask(const Subtask& subtask) const {
    cout << "Subtask ID: " << subtask.getId() << endl;
    cout << "Name: " << subtask.getName() << endl;
    cout << "Description: " << subtask.getDescription() << endl;
    cout << "Status: " << subtask.getStatusString() << endl;
    cout << "Task ID: " << subtask.getTaskId() << endl;

    if (subtask.getPreviousSubtaskId() != -1) {
        cout << "Previous Subtask ID: " << subtask.getPreviousSubtaskId() << endl;
    }
    cout << "-------------------" << endl;
}

void ProjectManager::updateTasksInProject(int projectId) {
    // This method updates the task objects within the project
    // Called during loading to maintain consistency
}

void ProjectManager::updateSubtasksInTask(int taskId) {
    // This method updates the subtask objects within the task
    // Called during loading to maintain consistency
}

int ProjectManager::generateProjectId() {
    return nextProjectId++;
}

int ProjectManager::generateTaskId() {
    return nextTaskId++;
}

int ProjectManager::generateSubtaskId() {
    return nextSubtaskId++;
}
