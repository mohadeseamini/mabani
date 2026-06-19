#include <iostream>
using namespace std;

struct TASK {
    string id;
    string name;
    string deadline;
    string priority;
    string description;
};

struct PLAN {
    string id;
    string name;
    string timeframe;
    TASK tasks[100]; // لیست تسک‌های پلن
    int taskCount = 0; // تعداد تسک‌های پلن
};

struct USER {
    string name;
    string username;
    string password;
    PLAN plans[100]; // لیست پلن‌های کاربر
    int planCount = 0; // تعداد پلن‌های کاربر
};

// بررسی اینکه کاربر ثبت نام کرده یانه
int finduser(USER users[], int usercount, string &username) {
    for (int i = 0; i < usercount; i++) {
        if (users[i].username == username) {
            return i;
        }
    }
    return -1;
}

// ثبت نام کاربر جدید
void Registration(USER users[], int &usercount, string &name, string &username, string &password) {
    USER newUser;
    newUser.name = name;
    newUser.username = username;
    newUser.password = password;
    newUser.planCount = 0; // تعداد پلن‌ها را صفر می‌کنیم
    users[usercount++] = newUser;
    cout << "User Registration Successfully! user " << name << " with username " << username << " was registered :)" << endl;
}

// اضافه کردن تسک به پلن
void AddTaskToPlan(PLAN &plan) {
    if (plan.taskCount >= 100) {
        cout << "Task limit reached! Cannot add more tasks to this plan." << endl;
        return;
    }

    TASK newTask;
    cout << "Enter task ID: ";
    cin >> newTask.id;
    cout << "Enter task name: ";
    cin.ignore(); // برای جلوگیری از مشکل getline
    getline(cin, newTask.name);
    cout << "Enter task deadline (YYYY-MM-DD): ";
    cin >> newTask.deadline;
    cout << "Enter task priority (high/medium/low): ";
    cin >> newTask.priority;
    cout << "Enter task description: ";
    cin.ignore();
    getline(cin, newTask.description);

    plan.tasks[plan.taskCount++] = newTask;
    cout << "تسک '" << newTask.name << "' با موفقیت به پلن اضافه شد." << endl;
}

// اضافه کردن پلن
void AddPlan(USER &user) {
    if (user.planCount >= 100) {
        cout << "Plan limit reached! Cannot add more plans." << endl;
        return;
    }

    PLAN newPlan;
    cout << "Enter plan ID: ";
    cin >> newPlan.id;
    cout << "Enter plan name: ";
    cin.ignore(); // برای جلوگیری از مشکل getline
    getline(cin, newPlan.name);
    cout << "Enter plan timeframe: ";
    getline(cin, newPlan.timeframe);

    // اضافه کردن پلن به لیست پلن‌های کاربر
    user.plans[user.planCount++] = newPlan;
    cout << "پلن '" << newPlan.name << "' با موفقیت اضافه شد." << endl;

    // اضافه کردن تسک‌ها به پلن
    char addMoreTasks;
    do {
        cout << "Do you want to add a task to this plan? (y/n): ";
        cin >> addMoreTasks;
        if (addMoreTasks == 'y' || addMoreTasks == 'Y') {
            AddTaskToPlan(user.plans[user.planCount - 1]);
        }
    } while (addMoreTasks == 'y' || addMoreTasks == 'Y');
}

// حذف پلن
void DeletePlan(USER &user) {
    string planId;
    cout << "Enter the ID of the plan you want to delete: ";
    cin >> planId;

    for (int i = 0; i < user.planCount; i++) {
        if (user.plans[i].id == planId) {
            // حذف پلن با جابجایی عناصر آرایه
            for (int j = i; j < user.planCount - 1; j++) {
                user.plans[j] = user.plans[j + 1];
            }
            user.planCount--;
            cout << "Plan with ID " << planId << " deleted successfully." << endl;
            return;
        }
    }
    cout << "Plan not found!" << endl;
}

// نمایش پلن‌ها
void ViewPlans(USER &user) {
    if (user.planCount == 0) {
        cout << "No plans found." << endl;
        return;
    }

    for (int i = 0; i < user.planCount; i++) {
        cout << "Plan " << i + 1 << ":" << endl;
        cout << "  ID: " << user.plans[i].id << endl;
        cout << "  Name: " << user.plans[i].name << endl;
        cout << "  Timeframe: " << user.plans[i].timeframe << endl;
        cout << "  Tasks: " << user.plans[i].taskCount << " tasks" << endl;
        for (int j = 0; j < user.plans[i].taskCount; j++) {
            cout << "    Task " << j + 1 << ":" << endl;
            cout << "      ID: " << user.plans[i].tasks[j].id << endl;
            cout << "      Name: " << user.plans[i].tasks[j].name << endl;
            cout << "      Deadline: " << user.plans[i].tasks[j].deadline << endl;
            cout << "      Priority: " << user.plans[i].tasks[j].priority << endl;
            cout << "      Description: " << user.plans[i].tasks[j].description << endl;
        }
        cout << "-------------------------" << endl;
    }
}

// ویرایش پلن
void EditPlan(USER &user) {
    string planId;
    cout << "Enter the ID of the plan you want to edit: ";
    cin >> planId;

    for (int i = 0; i < user.planCount; i++) {
        if (user.plans[i].id == planId) {
            cout << "Enter new plan name: ";
            cin.ignore();
            getline(cin, user.plans[i].name);
            cout << "Enter new plan timeframe: ";
            getline(cin, user.plans[i].timeframe);
            cout << "Plan with ID " << planId << " updated successfully." << endl;
            return;
        }
    }
    cout << "Plan not found!" << endl;
}

// ورود به سیستم
void login(USER users[], int &usercount, string &username, string &password) {
    int userindex = finduser(users, usercount, username);
    if (userindex != -1 && users[userindex].password == password) {
        cout << "Login successful. Welcome " << users[userindex].name << "!" << endl;

        // پنل کاربر
        while (true) {
            cout << "User Panel:" << endl;
            cout << "1. Add Plan" << endl;
            cout << "2. Delete Plan" << endl;
            cout << "3. View Plans" << endl;
            cout << "4. Edit Plan" << endl;
            cout << "5. Exit" << endl;
            int choice;
            cin >> choice;

            if (choice == 1) {
                // اضافه کردن پلن
                AddPlan(users[userindex]);
            } else if (choice == 2) {
                // حذف پلن
                DeletePlan(users[userindex]);
            } else if (choice == 3) {
                // نمایش پلن‌ها
                ViewPlans(users[userindex]);
            } else if (choice == 4) {
                // ویرایش پلن
                EditPlan(users[userindex]);
            } else if (choice == 5) {
                break;
            } else {
                cout << "Invalid choice!" << endl;
            }
        }
    } else {
        cout << "The username or password is incorrect." << endl;
    }
}

int main() {
    USER users[10000];
    int usercount = 0;
    string name, username, password;

    cout << "Hello. Please enter your username: ";
    cin >> username;

    int userindex = finduser(users, usercount, username);
    if (userindex == -1) {
        cout << "User not found! Please sign up." << endl;
        cout << "Please enter your name: ";
        cin >> name;
        cout << "Please enter your password: ";
        cin >> password;
        Registration(users, usercount, name, username, password);
    } else {
        cout << "Please enter your password: ";
        cin >> password;
        login(users, usercount, username, password);
    }

    return 0;
}