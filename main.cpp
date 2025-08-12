#include <iostream>
#include <string>
#include <limits>
#include "AuthManager.h"
#include "ProjectManager.h"
#include "User.h"
#include "Project.h"
#include "Task.h"
#include "Subtask.h"

using namespace std;

class Application {
private:
    AuthManager authManager;
    ProjectManager projectManager;

public:
    Application() : projectManager(&authManager) {}

    void run() {
        cout << "=== Project Management System ===" << endl;
        cout << "Welcome to the Project Management System!" << endl;

        while (true) {
            if (!authManager.isLoggedIn()) {
                showLoginMenu();
            } else if (authManager.isAdmin()) {
                showAdminMenu();
            } else if (authManager.isEmployee()) {
                showEmployeeMenu();
            }
        }
    }

private:
    void showLoginMenu() {
        cout << "\n=== LOGIN MENU ===" << endl;
        cout << "1. Login" << endl;
        cout << "2. Exit" << endl;
        cout << "Choose an option: ";

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                handleLogin();
                break;
            case 2:
                cout << "Goodbye!" << endl;
                exit(0);
            default:
                cout << "Invalid option!" << endl;
        }
    }

    void handleLogin() {
        string username, password;
        cout << "Username: ";
        getline(cin, username);
        cout << "Password: ";
        getline(cin, password);

        User* user = authManager.login(username, password);
        if (user) {
            cout << "Login successful! Welcome, " << user->getUsername() << endl;
        } else {
            cout << "Invalid username or password!" << endl;
        }
    }

    void showAdminMenu() {
        cout << "\n=== ADMIN MENU ===" << endl;
        cout << "1. Project Management" << endl;
        cout << "2. Task Management" << endl;
        cout << "3. Employee Management" << endl;
        cout << "4. View All Projects" << endl;
        cout << "5. View Specific Project" << endl;
        cout << "6. Logout" << endl;
        cout << "Choose an option: ";

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                showProjectManagementMenu();
                break;
            case 2:
                showTaskManagementMenu();
                break;
            case 3:
                showEmployeeManagementMenu();
                break;
            case 4:
                projectManager.displayAllProjects();
                break;
            case 5:
                viewSpecificProject();
                break;
            case 6:
                authManager.logout();
                cout << "Logged out successfully!" << endl;
                break;
            default:
                cout << "Invalid option!" << endl;
        }
    }

    void showProjectManagementMenu() {
        cout << "\n=== PROJECT MANAGEMENT ===" << endl;
        cout << "1. Add Project" << endl;
        cout << "2. Update Project" << endl;
        cout << "3. Delete Project" << endl;
        cout << "4. Set Project Status" << endl;
        cout << "5. Back to Main Menu" << endl;
        cout << "Choose an option: ";

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                addProject();
                break;
            case 2:
                updateProject();
                break;
            case 3:
                deleteProject();
                break;
            case 4:
                setProjectStatus();
                break;
            case 5:
                return;
            default:
                cout << "Invalid option!" << endl;
        }
    }

    void addProject() {
        string name, description;
        cout << "Project name: ";
        getline(cin, name);
        cout << "Project description: ";
        getline(cin, description);

        if (projectManager.addProject(name, description)) {
            cout << "Project added successfully!" << endl;
        } else {
            cout << "Failed to add project!" << endl;
        }
    }

    void updateProject() {
        int projectId;
        string name, description;

        cout << "Project ID to update: ";
        cin >> projectId;
        cin.ignore();

        Project* project = projectManager.getProjectById(projectId);
        if (!project) {
            cout << "Project not found!" << endl;
            return;
        }

        if (!project->canUpdate()) {
            cout << "Cannot update project in DOING status!" << endl;
            return;
        }

        cout << "New project name (current: " << project->getName() << "): ";
        getline(cin, name);
        cout << "New project description (current: " << project->getDescription() << "): ";
        getline(cin, description);

        if (projectManager.updateProject(projectId, name, description)) {
            cout << "Project updated successfully!" << endl;
        } else {
            cout << "Failed to update project!" << endl;
        }
    }

    void deleteProject() {
        int projectId;
        cout << "Project ID to delete: ";
        cin >> projectId;
        cin.ignore();

        Project* project = projectManager.getProjectById(projectId);
        if (!project) {
            cout << "Project not found!" << endl;
            return;
        }

        cout << "Are you sure you want to delete project '" << project->getName() << "'? (y/n): ";
        char confirm;
        cin >> confirm;
        cin.ignore();

        if (confirm == 'y' || confirm == 'Y') {
            if (projectManager.deleteProject(projectId)) {
                cout << "Project deleted successfully!" << endl;
            } else {
                cout << "Failed to delete project!" << endl;
            }
        }
    }

    void setProjectStatus() {
        int projectId, statusChoice;
        cout << "Project ID: ";
        cin >> projectId;
        cin.ignore();

        Project* project = projectManager.getProjectById(projectId);
        if (!project) {
            cout << "Project not found!" << endl;
            return;
        }

        cout << "Current status: " << project->getStatusString() << endl;
        cout << "New status:" << endl;
        cout << "1. NOT_STARTED" << endl;
        cout << "2. DOING" << endl;
        cout << "3. COMPLETED" << endl;
        cout << "Choose status: ";
        cin >> statusChoice;
        cin.ignore();

        ProjectStatus status;
        switch (statusChoice) {
            case 1: status = ProjectStatus::NOT_STARTED; break;
            case 2: status = ProjectStatus::DOING; break;
            case 3: status = ProjectStatus::COMPLETED; break;
            default:
                cout << "Invalid status!" << endl;
                return;
        }

        if (projectManager.setProjectStatus(projectId, status)) {
            cout << "Project status updated successfully!" << endl;
        } else {
            cout << "Failed to update project status!" << endl;
        }
    }

    void viewSpecificProject() {
        int projectId;
        cout << "Project ID: ";
        cin >> projectId;
        cin.ignore();

        Project* project = projectManager.getProjectById(projectId);
        if (project) {
            projectManager.displayProject(*project);
        } else {
            cout << "Project not found!" << endl;
        }
    }

    void showTaskManagementMenu() {
        cout << "\n=== TASK MANAGEMENT ===" << endl;
        cout << "1. Add Task" << endl;
        cout << "2. Add Related Task" << endl;
        cout << "3. Update Task" << endl;
        cout << "4. Delete Task" << endl;
        cout << "5. Assign Task to Employee" << endl;
        cout << "6. Unassign Task from Employee" << endl;
        cout << "7. Set Task Status" << endl;
        cout << "8. Add Subtask" << endl;
        cout << "9. Add Related Subtask" << endl;
        cout << "10. Back to Main Menu" << endl;
        cout << "Choose an option: ";

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                addTask();
                break;
            case 2:
                addRelatedTask();
                break;
            case 3:
                updateTask();
                break;
            case 4:
                deleteTask();
                break;
            case 5:
                assignTask();
                break;
            case 6:
                unassignTask();
                break;
            case 7:
                setTaskStatus();
                break;
            case 8:
                addSubtask();
                break;
            case 9:
                addRelatedSubtask();
                break;
            case 10:
                return;
            default:
                cout << "Invalid option!" << endl;
        }
    }

    void addTask() {
        int projectId;
        string name, description;

        cout << "Project ID: ";
        cin >> projectId;
        cin.ignore();

        if (!projectManager.getProjectById(projectId)) {
            cout << "Project not found!" << endl;
            return;
        }

        cout << "Task name: ";
        getline(cin, name);
        cout << "Task description: ";
        getline(cin, description);

        if (projectManager.addTask(projectId, name, description)) {
            cout << "Task added successfully!" << endl;
        } else {
            cout << "Failed to add task!" << endl;
        }
    }

    void addRelatedTask() {
        int projectId, previousTaskId;
        string name, description;

        cout << "Project ID: ";
        cin >> projectId;
        cout << "Previous Task ID: ";
        cin >> previousTaskId;
        cin.ignore();

        if (!projectManager.getProjectById(projectId)) {
            cout << "Project not found!" << endl;
            return;
        }

        if (!projectManager.getTaskById(previousTaskId)) {
            cout << "Previous task not found!" << endl;
            return;
        }

        cout << "Task name: ";
        getline(cin, name);
        cout << "Task description: ";
        getline(cin, description);

        if (projectManager.addRelatedTask(projectId, name, description, previousTaskId)) {
            cout << "Related task added successfully!" << endl;
        } else {
            cout << "Failed to add related task!" << endl;
        }
    }

    void updateTask() {
        int taskId;
        string name, description;

        cout << "Task ID to update: ";
        cin >> taskId;
        cin.ignore();

        Task* task = projectManager.getTaskById(taskId);
        if (!task) {
            cout << "Task not found!" << endl;
            return;
        }

        cout << "New task name (current: " << task->getName() << "): ";
        getline(cin, name);
        cout << "New task description (current: " << task->getDescription() << "): ";
        getline(cin, description);

        if (projectManager.updateTask(taskId, name, description)) {
            cout << "Task updated successfully!" << endl;
        } else {
            cout << "Failed to update task!" << endl;
        }
    }

    void deleteTask() {
        int taskId;
        cout << "Task ID to delete: ";
        cin >> taskId;
        cin.ignore();

        Task* task = projectManager.getTaskById(taskId);
        if (!task) {
            cout << "Task not found!" << endl;
            return;
        }

        cout << "Are you sure you want to delete task '" << task->getName() << "'? (y/n): ";
        char confirm;
        cin >> confirm;
        cin.ignore();

        if (confirm == 'y' || confirm == 'Y') {
            if (projectManager.deleteTask(taskId)) {
                cout << "Task deleted successfully!" << endl;
            } else {
                cout << "Failed to delete task!" << endl;
            }
        }
    }

    void assignTask() {
        int taskId;
        string username;

        cout << "Task ID: ";
        cin >> taskId;
        cin.ignore();
        cout << "Employee username: ";
        getline(cin, username);

        if (projectManager.assignTaskToEmployee(taskId, username)) {
            cout << "Task assigned successfully!" << endl;
        } else {
            cout << "Failed to assign task!" << endl;
        }
    }

    void unassignTask() {
        int taskId;
        string username;

        cout << "Task ID: ";
        cin >> taskId;
        cin.ignore();
        cout << "Employee username: ";
        getline(cin, username);

        if (projectManager.unassignTaskFromEmployee(taskId, username)) {
            cout << "Task unassigned successfully!" << endl;
        } else {
            cout << "Failed to unassign task!" << endl;
        }
    }

    void setTaskStatus() {
        int taskId, statusChoice;
        cout << "Task ID: ";
        cin >> taskId;
        cin.ignore();

        Task* task = projectManager.getTaskById(taskId);
        if (!task) {
            cout << "Task not found!" << endl;
            return;
        }

        cout << "Current status: " << task->getStatusString() << endl;
        cout << "New status:" << endl;
        cout << "1. NOT_STARTED" << endl;
        cout << "2. IN_PROGRESS" << endl;
        cout << "3. COMPLETED" << endl;
        cout << "Choose status: ";
        cin >> statusChoice;
        cin.ignore();

        TaskStatus status;
        switch (statusChoice) {
            case 1: status = TaskStatus::NOT_STARTED; break;
            case 2: status = TaskStatus::IN_PROGRESS; break;
            case 3: status = TaskStatus::COMPLETED; break;
            default:
                cout << "Invalid status!" << endl;
                return;
        }

        if (projectManager.setTaskStatus(taskId, status)) {
            cout << "Task status updated successfully!" << endl;
        } else {
            cout << "Failed to update task status!" << endl;
        }
    }

    void addSubtask() {
        int taskId;
        string name, description;

        cout << "Task ID: ";
        cin >> taskId;
        cin.ignore();

        if (!projectManager.getTaskById(taskId)) {
            cout << "Task not found!" << endl;
            return;
        }

        cout << "Subtask name: ";
        getline(cin, name);
        cout << "Subtask description: ";
        getline(cin, description);

        if (projectManager.addSubtask(taskId, name, description)) {
            cout << "Subtask added successfully!" << endl;
        } else {
            cout << "Failed to add subtask!" << endl;
        }
    }

    void addRelatedSubtask() {
        int taskId, previousSubtaskId;
        string name, description;

        cout << "Task ID: ";
        cin >> taskId;
        cout << "Previous Subtask ID: ";
        cin >> previousSubtaskId;
        cin.ignore();

        if (!projectManager.getTaskById(taskId)) {
            cout << "Task not found!" << endl;
            return;
        }

        if (!projectManager.getSubtaskById(previousSubtaskId)) {
            cout << "Previous subtask not found!" << endl;
            return;
        }

        cout << "Subtask name: ";
        getline(cin, name);
        cout << "Subtask description: ";
        getline(cin, description);

        if (projectManager.addRelatedSubtask(taskId, name, description, previousSubtaskId)) {
            cout << "Related subtask added successfully!" << endl;
        } else {
            cout << "Failed to add related subtask!" << endl;
        }
    }

    void showEmployeeManagementMenu() {
        cout << "\n=== EMPLOYEE MANAGEMENT ===" << endl;
        cout << "1. Add Employee" << endl;
        cout << "2. View All Employees" << endl;
        cout << "3. Back to Main Menu" << endl;
        cout << "Choose an option: ";

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                addEmployee();
                break;
            case 2:
                viewAllEmployees();
                break;
            case 3:
                return;
            default:
                cout << "Invalid option!" << endl;
        }
    }

    void addEmployee() {
        string username, password, name, ville, address;

        cout << "Username: ";
        getline(cin, username);
        cout << "Password: ";
        getline(cin, password);
        cout << "Full Name: ";
        getline(cin, name);
        cout << "City: ";
        getline(cin, ville);
        cout << "Address: ";
        getline(cin, address);

        if (authManager.addEmployee(username, password, name, ville, address)) {
            cout << "Employee added successfully!" << endl;
        } else {
            cout << "Failed to add employee (username might already exist)!" << endl;
        }
    }

    void viewAllEmployees() {
        vector<Employee*> employees = authManager.getAllEmployees();

        if (employees.empty()) {
            cout << "No employees found." << endl;
            return;
        }

        cout << "\n=== ALL EMPLOYEES ===" << endl;
        for (const auto& employee : employees) {
            cout << "Username: " << employee->getUsername() << endl;
            cout << "Name: " << employee->getName() << endl;
            cout << "City: " << employee->getVille() << endl;
            cout << "Address: " << employee->getAddress() << endl;

            vector<int> taskIds = employee->getAssignedTaskIds();
            cout << "Assigned Tasks: ";
            if (taskIds.empty()) {
                cout << "None";
            } else {
                for (size_t i = 0; i < taskIds.size(); i++) {
                    cout << taskIds[i];
                    if (i < taskIds.size() - 1) cout << ", ";
                }
            }
            cout << endl << "-------------------" << endl;
        }
    }

    void showEmployeeMenu() {
        cout << "\n=== EMPLOYEE MENU ===" << endl;
        cout << "1. View My Tasks" << endl;
        cout << "2. Update Task Status" << endl;
        cout << "3. Update Subtask Status" << endl;
        cout << "4. Logout" << endl;
        cout << "Choose an option: ";

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                viewMyTasks();
                break;
            case 2:
                updateMyTaskStatus();
                break;
            case 3:
                updateMySubtaskStatus();
                break;
            case 4:
                authManager.logout();
                cout << "Logged out successfully!" << endl;
                break;
            default:
                cout << "Invalid option!" << endl;
        }
    }

    void viewMyTasks() {
        string username = authManager.getCurrentUser()->getUsername();
        projectManager.displayTasksForEmployee(username);
    }

    void updateMyTaskStatus() {
        int taskId, statusChoice;
        string username = authManager.getCurrentUser()->getUsername();

        cout << "Task ID to update: ";
        cin >> taskId;
        cin.ignore();

        Task* task = projectManager.getTaskById(taskId);
        if (!task) {
            cout << "Task not found!" << endl;
            return;
        }

        if (!task->isAssignedToEmployee(username)) {
            cout << "You are not assigned to this task!" << endl;
            return;
        }

        cout << "Current status: " << task->getStatusString() << endl;
        cout << "New status:" << endl;
        cout << "1. NOT_STARTED" << endl;
        cout << "2. IN_PROGRESS" << endl;
        cout << "3. COMPLETED" << endl;
        cout << "Choose status: ";
        cin >> statusChoice;
        cin.ignore();

        TaskStatus status;
        switch (statusChoice) {
            case 1: status = TaskStatus::NOT_STARTED; break;
            case 2: status = TaskStatus::IN_PROGRESS; break;
            case 3: status = TaskStatus::COMPLETED; break;
            default:
                cout << "Invalid status!" << endl;
                return;
        }

        if (projectManager.setTaskStatus(taskId, status)) {
            cout << "Task status updated successfully!" << endl;
        } else {
            cout << "Failed to update task status!" << endl;
        }
    }

    void updateMySubtaskStatus() {
        int subtaskId, statusChoice;
        string username = authManager.getCurrentUser()->getUsername();

        cout << "Subtask ID to update: ";
        cin >> subtaskId;
        cin.ignore();

        Subtask* subtask = projectManager.getSubtaskById(subtaskId);
        if (!subtask) {
            cout << "Subtask not found!" << endl;
            return;
        }

        Task* task = projectManager.getTaskById(subtask->getTaskId());
        if (!task || !task->isAssignedToEmployee(username)) {
            cout << "You are not assigned to the task containing this subtask!" << endl;
            return;
        }

        cout << "Current status: " << subtask->getStatusString() << endl;
        cout << "New status:" << endl;
        cout << "1. NOT_STARTED" << endl;
        cout << "2. IN_PROGRESS" << endl;
        cout << "3. COMPLETED" << endl;
        cout << "Choose status: ";
        cin >> statusChoice;
        cin.ignore();

        SubtaskStatus status;
        switch (statusChoice) {
            case 1: status = SubtaskStatus::NOT_STARTED; break;
            case 2: status = SubtaskStatus::IN_PROGRESS; break;
            case 3: status = SubtaskStatus::COMPLETED; break;
            default:
                cout << "Invalid status!" << endl;
                return;
        }

        if (projectManager.setSubtaskStatus(subtaskId, status)) {
            cout << "Subtask status updated successfully!" << endl;
        } else {
            cout << "Failed to update subtask status!" << endl;
        }
    }
};

int main() {
    Application app;
    app.run();
    return 0;
}
