#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

// ============================================================
// GROUP HUB - learning version
// Data is stored in one readable text file: Cpp_Project1_DB.txt
// ============================================================

const int MAX_MEMBERS = 30;
const int MAX_TASKS = 200;
const int MAX_EVENTS = 100;
const int MAX_NOTES = 100;
const int MAX_TRANSACTIONS = 500;

string memberName[MAX_MEMBERS];
string memberPassword[MAX_MEMBERS];
double wallet[MAX_MEMBERS];
int memberActive[MAX_MEMBERS];
int memberCount = 1;
string groupName = "Group Hub";

string taskTitle[MAX_TASKS], taskDate[MAX_TASKS];
int taskOwner[MAX_TASKS], taskPublic[MAX_TASKS], taskCompleted[MAX_TASKS];
int taskCount = 0;

string eventName[MAX_EVENTS], eventDate[MAX_EVENTS], eventDetails[MAX_EVENTS];
int eventCount = 0;

string notes[MAX_NOTES];
int noteAuthor[MAX_NOTES], noteCount = 0;

// A transaction record explains why a wallet balance changed.
string transactionTime[MAX_TRANSACTIONS];
string transactionType[MAX_TRANSACTIONS];
string transactionFrom[MAX_TRANSACTIONS];
string transactionTo[MAX_TRANSACTIONS];
double transactionAmount[MAX_TRANSACTIONS];
int transactionCount = 0;

// Return the current computer date and time as readable text.
string currentDateTime()
{
    time_t now = time(0);
    tm *local = localtime(&now);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local);
    return buffer;
}

// Read one complete line of text. getline allows spaces in names/titles.
string getText(string message)
{
    string value;
    cout << message;
    getline(cin, value);
    return value;
}

// Read an integer safely. If the user types letters, ask again.
int getNumber(string message)
{
    int number;
    while (true)
    {
        cout << message;
        if (cin >> number)
        {
            cin.ignore(10000, '\n');
            return number;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Please enter a valid number.\n";
    }
}

// Read a positive money amount.
double getAmount(string message)
{
    double amount;
    while (true)
    {
        cout << message;
        if (cin >> amount)
        {
            cin.ignore(10000, '\n');
            if (amount > 0)
                return amount;
        }
        else
        {
            cin.clear();
            cin.ignore(10000, '\n');
        }
        cout << "Enter a valid amount greater than zero.\n";
    }
}

// Search active members by exact name. Return array position or -1.
int findMember(string name)
{
    for (int i = 0; i < memberCount; i++)
        if (memberActive[i] == 1 && memberName[i] == name)
            return i;
    return -1;
}

// Add a transaction to the in-memory transaction history.
void addTransaction(string type, string from, string to, double amount)
{
    if (transactionCount >= MAX_TRANSACTIONS)
        return;

    transactionTime[transactionCount] = currentDateTime();
    transactionType[transactionCount] = type;
    transactionFrom[transactionCount] = from;
    transactionTo[transactionCount] = to;
    transactionAmount[transactionCount] = amount;
    transactionCount++;
}

// Write a labeled, readable data file instead of a stream of unexplained values.
void saveData()
{
    ofstream file("Cpp_Project1_DB.txt");

    if (!file)
    {
        cout << "Could not save data file.\n";
        return;
    }

    file << "========== GROUP HUB DATA ==========\n";
    file << "Last saved: " << currentDateTime() << "\n";
    file << "Group name: " << groupName << "\n\n";

    file << "[MEMBERS]\n";
    file << "Member count: " << memberCount << "\n";
    for (int i = 0; i < memberCount; i++)
    {
        file << "Member record: " << i + 1 << "\n";
        file << "Name: " << memberName[i] << "\n";
        file << "Password: " << memberPassword[i] << "\n";
        file << "Wallet balance: " << fixed << setprecision(2) << wallet[i] << "\n";
        file << "Active: " << memberActive[i] << "\n";
    }

    file << "\n[TASKS]\n";
    file << "Task count: " << taskCount << "\n";
    for (int i = 0; i < taskCount; i++)
    {
        file << "Task record: " << i + 1 << "\n";
        file << "Title: " << taskTitle[i] << "\n";
        file << "Date: " << taskDate[i] << "\n";
        file << "Owner number: " << taskOwner[i] + 1 << "\n";
        file << "Public: " << taskPublic[i] << "\n";
        file << "Completed: " << taskCompleted[i] << "\n";
    }

    file << "\n[CALENDAR EVENTS]\n";
    file << "Event count: " << eventCount << "\n";
    for (int i = 0; i < eventCount; i++)
    {
        file << "Event record: " << i + 1 << "\n";
        file << "Event name: " << eventName[i] << "\n";
        file << "Date: " << eventDate[i] << "\n";
        file << "Details: " << eventDetails[i] << "\n";
    }

    file << "\n[GROUP NOTES]\n";
    file << "Note count: " << noteCount << "\n";
    for (int i = 0; i < noteCount; i++)
    {
        file << "Note: " << notes[i] << "\n";
        file << "Author number: " << noteAuthor[i] + 1 << "\n";
    }

    file << "\n[WALLET TRANSACTIONS]\n";
    file << "Transaction count: " << transactionCount << "\n";
    for (int i = 0; i < transactionCount; i++)
    {
        file << "Transaction record: " << i + 1 << "\n";
        file << "Date and time: " << transactionTime[i] << "\n";
        file << "Type: " << transactionType[i] << "\n";
        file << "From: " << transactionFrom[i] << "\n";
        file << "To: " << transactionTo[i] << "\n";
        file << "Amount: " << fixed << setprecision(2) << transactionAmount[i] << "\n";
    }

    file.close();
}

// Read a line such as "Name: Omkar" and return the part after ": ".
string readValue(ifstream &file)
{
    string line;
    if (!getline(file, line))
        return "";

    size_t position = line.find(": ");
    if (position == string::npos)
        return "";
    return line.substr(position + 2);
}

int toInt(string value)
{
    stringstream convert(value);
    int number = 0;
    convert >> number;
    return number;
}

double toDouble(string value)
{
    stringstream convert(value);
    double number = 0;
    convert >> number;
    return number;
}

// Load the saved values in the same order in which saveData() writes them.
void loadData()
{
    ifstream file("Cpp_Project1_DB.txt");

    if (!file)
    {
        // First launch only: create the default account.
        memberName[0] = "Member1";
        memberPassword[0] = "1234";
        wallet[0] = 0;
        memberActive[0] = 1;
        return;
    }

    string line, value;

    // Read the file header. This also supports the older file format
    // which did not yet contain a saved group name.
    getline(file, line); // File title
    getline(file, line); // Last saved
    getline(file, line); // Group name in new format, or blank in old format

    if (line.find("Group name: ") == 0)
    {
        groupName = line.substr(12);
        getline(file, line); // Blank line
        getline(file, line); // [MEMBERS]
    }
    else
    {
        getline(file, line); // [MEMBERS] in older format
    }

    memberCount = toInt(readValue(file));
    if (memberCount < 1 || memberCount > MAX_MEMBERS)
        memberCount = 1;

    for (int i = 0; i < memberCount; i++)
    {
        getline(file, line); // Member record label
        memberName[i] = readValue(file);
        memberPassword[i] = readValue(file);
        wallet[i] = toDouble(readValue(file));
        memberActive[i] = toInt(readValue(file));
    }

    getline(file, line); // blank
    getline(file, line); // [TASKS]
    taskCount = toInt(readValue(file));
    if (taskCount < 0 || taskCount > MAX_TASKS) taskCount = 0;

    for (int i = 0; i < taskCount; i++)
    {
        getline(file, line);
        taskTitle[i] = readValue(file);
        taskDate[i] = readValue(file);
        taskOwner[i] = toInt(readValue(file)) - 1;
        taskPublic[i] = toInt(readValue(file));
        taskCompleted[i] = toInt(readValue(file));
    }

    getline(file, line);
    getline(file, line);
    eventCount = toInt(readValue(file));
    if (eventCount < 0 || eventCount > MAX_EVENTS) eventCount = 0;

    for (int i = 0; i < eventCount; i++)
    {
        getline(file, line);
        eventName[i] = readValue(file);
        eventDate[i] = readValue(file);
        eventDetails[i] = readValue(file);
    }

    getline(file, line);
    getline(file, line);
    noteCount = toInt(readValue(file));
    if (noteCount < 0 || noteCount > MAX_NOTES) noteCount = 0;

    for (int i = 0; i < noteCount; i++)
    {
        notes[i] = readValue(file);
        noteAuthor[i] = toInt(readValue(file)) - 1;
    }

    getline(file, line);
    getline(file, line);
    transactionCount = toInt(readValue(file));
    if (transactionCount < 0 || transactionCount > MAX_TRANSACTIONS)
        transactionCount = 0;

    for (int i = 0; i < transactionCount; i++)
    {
        getline(file, line);
        transactionTime[i] = readValue(file);
        transactionType[i] = readValue(file);
        transactionFrom[i] = readValue(file);
        transactionTo[i] = readValue(file);
        transactionAmount[i] = toDouble(readValue(file));
    }

    file.close();
}

// Register a new account or finish a pending member's registration.
void newMember()
{
    cout << "\n========== NEW MEMBER ==========\n";
    string name = getText("Enter member name: ");
    if (name == "")
    {
        cout << "Name cannot be empty.\n";
        return;
    }

    int position = findMember(name);
    if (position != -1 && memberPassword[position] != "")
    {
        cout << "This member already has an account.\n";
        return;
    }

    if (position == -1)
    {
        if (memberCount >= MAX_MEMBERS)
        {
            cout << "Member limit reached.\n";
            return;
        }
        position = memberCount++;
        memberName[position] = name;
        wallet[position] = 0;
        memberActive[position] = 1;
    }

    string password = getText("Create password: ");
    if (password == "")
    {
        cout << "Password cannot be empty.\n";
        return;
    }

    memberPassword[position] = password;
    saveData();
    cout << "Account created successfully.\n";
}

// One temporary calendar item. It does not change the original task/event arrays.
struct CalendarItem
{
    string date;
    string title;
    string details;
    string type;
    int originalID;
};

// Display calendar items in chronological order using Bubble Sort.
// YYYY-MM-DD text dates sort correctly when entered in that exact format.
void showSortedCalendar(int currentMember, int personalMode)
{
    CalendarItem items[MAX_TASKS + MAX_EVENTS];
    int count = 0;

    // Add eligible tasks to the temporary list.
    for (int i = 0; i < taskCount; i++)
    {
        if (taskTitle[i] != "")
        {
            if ((personalMode == 1 && taskPublic[i] == 0 && taskOwner[i] == currentMember) ||
                (personalMode == 0 && taskPublic[i] == 1))
            {
                items[count].date = taskDate[i];
                items[count].title = taskTitle[i];
                items[count].details = taskCompleted[i] ? "Completed" : "Pending";
                items[count].type = personalMode ? "MY TASK" : "GROUP TASK";
                items[count].originalID = i;
                count++;
            }
        }
    }

    // Group calendar also includes shared calendar events.
    if (personalMode == 0)
    {
        for (int i = 0; i < eventCount; i++)
        {
            items[count].date = eventDate[i];
            items[count].title = eventName[i];
            items[count].details = eventDetails[i];
            items[count].type = "EVENT";
            items[count].originalID = i;
            count++;
        }
    }

    // Bubble Sort: upcoming dates first (nearest to farthest).
    // Past dates are placed afterwards, with the most recent past date first.
    string today = currentDateTime().substr(0, 10);
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            bool firstIsPast = (items[j].date < today);
            bool secondIsPast = (items[j + 1].date < today);
            bool shouldSwap = false;

            if (firstIsPast && !secondIsPast)
                shouldSwap = true;
            else if (firstIsPast == secondIsPast)
            {
                if (!firstIsPast && items[j].date > items[j + 1].date)
                    shouldSwap = true; // Upcoming: ascending
                else if (firstIsPast && items[j].date < items[j + 1].date)
                    shouldSwap = true; // Past: most recent first
            }

            if (shouldSwap)
            {
                CalendarItem temporary = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temporary;
            }
        }
    }

    if (count == 0)
    {
        cout << "No calendar items found.\n";
        return;
    }

    cout << "\n--- " << (personalMode ? "PERSONAL CALENDAR" : "GROUP CALENDAR")
         << " (nearest date first) ---\n";
    for (int i = 0; i < count; i++)
    {
        cout << items[i].date << " | [" << items[i].type << "] "
             << items[i].title << " | " << items[i].details << "\n";
    }
}

// Show matching items for one date in the selected calendar.
void showCalendarDate(string date, int currentMember, int personalMode)
{
    bool found = false;
    cout << "\n========== CALENDAR: " << date << " ==========\n";

    for (int i = 0; i < taskCount; i++)
    {
        bool allowed = personalMode
            ? (taskPublic[i] == 0 && taskOwner[i] == currentMember)
            : (taskPublic[i] == 1);

        if (taskTitle[i] != "" && allowed && taskDate[i] == date)
        {
            found = true;
            cout << (personalMode ? "[MY TASK] " : "[GROUP TASK] ") << taskTitle[i]
                 << " | " << (taskCompleted[i] ? "Completed" : "Pending") << "\n";
        }
    }

    if (personalMode == 0)
    {
        for (int i = 0; i < eventCount; i++)
        {
            if (eventDate[i] == date)
            {
                found = true;
                cout << "[EVENT] " << eventName[i] << " | " << eventDetails[i] << "\n";
            }
        }
    }

    if (!found)
        cout << "No items on this date.\n";
}

// Add and view personal or public tasks.
void taskMenu(int currentMember, int publicMode)
{
    while (true)
    {
        cout << "\n========== " << (publicMode ? "PUBLIC GROUP TASKS" : "MY TASKS") << " ==========\n";
        cout << "1. Add Task\n2. View Tasks\n3. Complete Task\n4. Delete Task\n0. Back\n";
        int choice = getNumber("Enter choice: ");

        if (choice == 0) return;

        if (choice == 1)
        {
            if (taskCount >= MAX_TASKS) { cout << "Task limit reached.\n"; continue; }
            taskTitle[taskCount] = getText("Task title: ");
            taskDate[taskCount] = getText("Due date (YYYY-MM-DD): ");
            taskOwner[taskCount] = currentMember;
            taskPublic[taskCount] = publicMode;
            taskCompleted[taskCount] = 0;
            taskCount++;
            saveData();
            cout << "Task saved.\n";
        }
        else if (choice == 2)
        {
            bool found = false;
            for (int i = 0; i < taskCount; i++)
            {
                if (taskTitle[i] != "" && taskPublic[i] == publicMode &&
                    (publicMode == 1 || taskOwner[i] == currentMember))
                {
                    found = true;
                    cout << "\nTask ID: " << i + 1 << "\nTitle: " << taskTitle[i]
                         << "\nDate: " << taskDate[i]
                         << "\nStatus: " << (taskCompleted[i] ? "Completed" : "Pending") << "\n";
                }
            }
            if (!found) cout << "No tasks found.\n";
        }
        else if (choice == 3 || choice == 4)
        {
            int id = getNumber("Enter task ID: ") - 1;
            if (id < 0 || id >= taskCount || taskTitle[id] == "" ||
                taskPublic[id] != publicMode ||
                (publicMode == 0 && taskOwner[id] != currentMember))
            {
                cout << "Invalid task ID or no access.\n";
            }
            else
            {
                if (choice == 3)
                {
                    taskCompleted[id] = 1;
                    cout << "Task marked completed.\n";
                }
                else if (taskOwner[id] != currentMember)
                    cout << "You can delete only your own tasks.\n";
                else
                {
                    taskTitle[id] = "";
                    cout << "Task deleted.\n";
                }
                saveData();
            }
        }
        else cout << "Invalid choice.\n";
    }
}

// Calendar menu: group view and personal view are kept separate.
void calendarMenu(int currentMember)
{
    while (true)
    {
        cout << "\n========== CALENDAR ==========\n";
        cout << "1. Group Calendar\n2. Personal Calendar\n3. Add Group Calendar Event\n0. Back\n";
        int choice = getNumber("Enter choice: ");

        if (choice == 0) return;
        else if (choice == 1 || choice == 2)
        {
            int personalMode = (choice == 2);
            showSortedCalendar(currentMember, personalMode);
            string filter = getText("Enter a date to filter, or press Enter to return: ");
            if (filter != "")
                showCalendarDate(filter, currentMember, personalMode);
        }
        else if (choice == 3)
        {
            if (eventCount >= MAX_EVENTS) { cout << "Event limit reached.\n"; continue; }
            eventName[eventCount] = getText("Event name: ");
            eventDate[eventCount] = getText("Event date (YYYY-MM-DD): ");
            eventDetails[eventCount] = getText("Event details: ");
            eventCount++;
            saveData();
            cout << "Calendar event added.\n";
        }
        else cout << "Invalid choice.\n";
    }
}

// Search and sort utilities. Sorting uses temporary index arrays,
// so original records and task IDs remain unchanged.
void searchSortMenu(int currentMember)
{
    while (true)
    {
        cout << "\n========== SEARCH & SORT ==========\n";
        cout << "1. Search Member by Name\n2. Search Tasks by Title\n";
        cout << "3. Search Calendar Events by Name\n4. View Members Sorted by Name\n";
        cout << "5. View Wallet Transactions Sorted by Amount\n0. Back\n";
        int choice = getNumber("Enter choice: ");
        if (choice == 0) return;

        if (choice == 1)
        {
            string query = getText("Enter member name: ");
            int position = findMember(query);
            if (position == -1) cout << "Member not found.\n";
            else cout << "Found: " << memberName[position] << " | Member number: " << position + 1 << "\n";
        }
        else if (choice == 2)
        {
            string query = getText("Enter task title or part of it: ");
            bool found = false;
            for (int i = 0; i < taskCount; i++)
            {
                bool accessible = taskPublic[i] == 1 || taskOwner[i] == currentMember;
                if (taskTitle[i] != "" && accessible && taskTitle[i].find(query) != string::npos)
                {
                    found = true;
                    cout << "ID: " << i + 1 << " | " << taskTitle[i] << " | " << taskDate[i]
                         << (taskPublic[i] ? " | Group task\n" : " | Personal task\n");
                }
            }
            if (!found) cout << "No matching tasks found.\n";
        }
        else if (choice == 3)
        {
            string query = getText("Enter event name or part of it: ");
            bool found = false;
            for (int i = 0; i < eventCount; i++)
                if (eventName[i].find(query) != string::npos)
                {
                    found = true;
                    cout << eventDate[i] << " | " << eventName[i] << " | " << eventDetails[i] << "\n";
                }
            if (!found) cout << "No matching events found.\n";
        }
        else if (choice == 4)
        {
            int order[MAX_MEMBERS];
            int count = 0;
            for (int i = 0; i < memberCount; i++)
                if (memberActive[i]) order[count++] = i;

            for (int i = 0; i < count - 1; i++)
                for (int j = 0; j < count - i - 1; j++)
                    if (memberName[order[j]] > memberName[order[j + 1]])
                    {
                        int temp = order[j]; order[j] = order[j + 1]; order[j + 1] = temp;
                    }
            cout << "--- Members A to Z ---\n";
            for (int i = 0; i < count; i++) cout << memberName[order[i]] << "\n";
        }
        else if (choice == 5)
        {
            int order[MAX_TRANSACTIONS];
            for (int i = 0; i < transactionCount; i++) order[i] = i;
            for (int i = 0; i < transactionCount - 1; i++)
                for (int j = 0; j < transactionCount - i - 1; j++)
                    if (transactionAmount[order[j]] > transactionAmount[order[j + 1]])
                    {
                        int temp = order[j]; order[j] = order[j + 1]; order[j + 1] = temp;
                    }
            if (transactionCount == 0) cout << "No transactions to sort.\n";
            for (int i = 0; i < transactionCount; i++)
            {
                int k = order[i];
                cout << "Rs. " << fixed << setprecision(2) << transactionAmount[k]
                     << " | " << transactionType[k] << " | " << transactionTime[k] << "\n";
            }
        }
        else cout << "Invalid choice.\n";
    }
}

void notesMenu(int currentMember)
{
    while (true)
    {
        cout << "\n========== GROUP NOTES ==========\n1. Add Note\n2. View Notes\n0. Back\n";
        int choice = getNumber("Enter choice: ");
        if (choice == 0) return;

        if (choice == 1)
        {
            if (noteCount >= MAX_NOTES) { cout << "Note limit reached.\n"; continue; }
            notes[noteCount] = getText("Enter note: ");
            noteAuthor[noteCount] = currentMember;
            noteCount++;
            saveData();
            cout << "Note saved.\n";
        }
        else if (choice == 2)
        {
            for (int i = 0; i < noteCount; i++)
                cout << "\nNote: " << notes[i] << "\nPosted by: "
                     << memberName[noteAuthor[i]] << "\n";
        }
        else cout << "Invalid choice.\n";
    }
}

void walletMenu(int currentMember)
{
    while (true)
    {
        cout << "\n========== MY WALLET ==========\n";
        cout << "1. View Balance\n2. Add Money (outside deposit)\n";
        cout << "3. Spend Money Outside Group\n4. Transfer to Group Member\n";
        cout << "5. View Transaction History\n0. Back\n";
        int choice = getNumber("Enter choice: ");

        if (choice == 0) return;

        if (choice == 1)
            cout << "Your balance: Rs. " << fixed << setprecision(2) << wallet[currentMember] << "\n";

        else if (choice == 2)
        {
            double amount = getAmount("Deposit amount: Rs. ");
            wallet[currentMember] += amount;
            addTransaction("Outside deposit", "Outside", memberName[currentMember], amount);
            saveData();
            cout << "Deposit added. Group total increased.\n";
        }
        else if (choice == 3)
        {
            double amount = getAmount("Outside spending amount: Rs. ");
            if (amount > wallet[currentMember])
                cout << "Insufficient balance.\n";
            else
            {
                wallet[currentMember] -= amount;
                addTransaction("Outside spending", memberName[currentMember], "Outside", amount);
                saveData();
                cout << "Spending recorded. Your balance and group total decreased.\n";
            }
        }
        else if (choice == 4)
        {
            string receiver = getText("Enter receiving member name: ");
            int target = findMember(receiver);
            if (target == -1 || target == currentMember)
            {
                cout << "Member not found or cannot transfer to yourself.\n";
                continue;
            }
            double amount = getAmount("Transfer amount: Rs. ");
            if (amount > wallet[currentMember])
                cout << "Insufficient balance.\n";
            else
            {
                wallet[currentMember] -= amount;
                wallet[target] += amount;
                addTransaction("Internal transfer", memberName[currentMember], memberName[target], amount);
                saveData();
                cout << "Transfer complete. Personal balances changed; group total stays the same.\n";
            }
        }
        else if (choice == 5)
        {
            if (transactionCount == 0) cout << "No transactions yet.\n";
            for (int i = 0; i < transactionCount; i++)
                cout << transactionTime[i] << " | " << transactionType[i]
                     << " | From: " << transactionFrom[i]
                     << " | To: " << transactionTo[i]
                     << " | Rs. " << fixed << setprecision(2) << transactionAmount[i] << "\n";
        }
        else cout << "Invalid choice.\n";
    }
}

void manageGroup(int currentMember)
{
    while (true)
    {
        cout << "\n========== MANAGE GROUP ==========\n";
        cout << "1. View All Members\n2. Add New Member\n3. Delete Member\n";
        cout << "4. View Public Tasks\n5. View Total Group Money\n0. Back\n";
        int choice = getNumber("Enter choice: ");

        if (choice == 0) return;

        if (choice == 1)
        {
            for (int i = 0; i < memberCount; i++)
                if (memberActive[i])
                    cout << i + 1 << ". " << memberName[i]
                         << (memberPassword[i] == "" ? " (Account pending)" : "") << "\n";
            cout << "Your account: " << memberName[currentMember]
                 << " | Password: " << memberPassword[currentMember] << "\n";
        }
        else if (choice == 2)
        {
            if (memberCount >= MAX_MEMBERS) { cout << "Member limit reached.\n"; continue; }
            string name = getText("Enter new member name: ");
            if (name == "" || findMember(name) != -1)
                cout << "Invalid or existing name.\n";
            else
            {
                memberName[memberCount] = name;
                memberPassword[memberCount] = "";
                wallet[memberCount] = 0;
                memberActive[memberCount] = 1;
                memberCount++;
                saveData();
                cout << "Name added. They can set a password using New Member.\n";
            }
        }
        else if (choice == 3)
        {
            int position = getNumber("Enter member number to delete: ") - 1;
            if (position < 0 || position >= memberCount || !memberActive[position] ||
                position == currentMember)
                cout << "Invalid member number or cannot delete your own account.\n";
            else
            {
                memberActive[position] = 0;
                saveData();
                cout << "Member deactivated.\n";
            }
        }
        else if (choice == 4)
        {
            bool found = false;
            for (int i = 0; i < taskCount; i++)
                if (taskTitle[i] != "" && taskPublic[i] == 1)
                {
                    found = true;
                    cout << "\nID: " << i + 1 << " | " << taskTitle[i]
                         << " | " << taskDate[i]
                         << " | " << (taskCompleted[i] ? "Completed" : "Pending") << "\n";
                }
            if (!found) cout << "No public tasks.\n";
        }
        else if (choice == 5)
        {
            double total = 0;
            for (int i = 0; i < memberCount; i++)
                if (memberActive[i]) total += wallet[i];
            cout << "Total group money: Rs. " << fixed << setprecision(2) << total << "\n";
        }
        else cout << "Invalid choice.\n";
    }
}

void memberDashboard(int currentMember)
{
    while (true)
    {
        cout << "\n========== " << groupName << " | WELCOME, " << memberName[currentMember] << " ==========\n";
        cout << "1. My Tasks\n2. Public Group Tasks\n3. Calendar\n";
        cout << "4. Group Notes\n5. My Wallet\n6. Manage Group\n7. Search & Sort\n8. Logout\n";
        int choice = getNumber("Enter choice: ");

        if (choice == 1) taskMenu(currentMember, 0);
        else if (choice == 2) taskMenu(currentMember, 1);
        else if (choice == 3) calendarMenu(currentMember);
        else if (choice == 4) notesMenu(currentMember);
        else if (choice == 5) walletMenu(currentMember);
        else if (choice == 6) manageGroup(currentMember);
        else if (choice == 7) searchSortMenu(currentMember);
        else if (choice == 8) { saveData(); cout << "Logged out.\n"; return; }
        else cout << "Invalid choice.\n";
    }
}


// Change the shared group name. It is saved in the database file.
void changeGroupName()
{
    cout << "\nCurrent group name: " << groupName << "\n";
    string newName = getText("Enter new group name: ");
    if (newName == "")
        cout << "Group name cannot be empty.\n";
    else
    {
        groupName = newName;
        saveData();
        cout << "Group name updated.\n";
    }
}

void login()
{
    cout << "\n========== MEMBER LOGIN ==========\n";
    cout << "Default account: Member1 | Password: 1234\n";
    string name = getText("Enter member name: ");
    string password = getText("Enter password: ");
    int position = findMember(name);

    if (position == -1 || memberPassword[position] == "" ||
        memberPassword[position] != password)
    {
        cout << "Invalid name or password.\n";
        return;
    }

    cout << "Login successful.\n";
    memberDashboard(position);
}

int main()
{
    loadData();

    while (true)
    {
        cout << "\n========== " << groupName << " ==========\n";
        cout << "1. Login\n2. New Member\n3. Change Group Name\n4. Exit Application\n";
        int choice = getNumber("Enter choice: ");

        if (choice == 1) login();
        else if (choice == 2) newMember();
        else if (choice == 3) changeGroupName();
        else if (choice == 4)
        {
            saveData();
            cout << "Data saved at " << currentDateTime() << "\n";
            cout << "Thank you for using Group Hub!\n";
            break;
        }
        else cout << "Invalid choice.\n";
    }

    return 0;
}

