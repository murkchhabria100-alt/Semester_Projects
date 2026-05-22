// ===== HEADER FILES =====
#include <iostream>   // For input/output (cin, cout)
#include <fstream>    // For file handling
#include <sstream>    // For string stream
#include <iomanip>    // For table formatting (setw)
#include <vector>     // For using vector
#include <string>     // For string type
#include <limits>     // For numeric_limits
#include <cstdio>     // For remove() and rename()

using namespace std;

// ===== STRUCT TO STORE STUDENT DATA =====
struct Student {
    string name;
    string roll;
    string gmail;
};

// ===== STRUCT TO STORE COMPLAINT DATA =====
struct Complaint {
    string id;
    string roll;
    string category;
    string details;
    string status;
};

// ===== FUNCTION TO ADJUST TEXT IN TABLE =====
string fitText(const string& text, int width) {
    // If text fits in column width, return it
    if (text.length() <= width)
        return text;

    // Otherwise, cut text and add "..."
    return text.substr(0, width - 3) + "...";
}

// ===== FUNCTION TO VALIDATE GMAIL =====
bool validateEmail(const string& email) {
    // Gmail must end with "@gmail.com"
    return email.length() > 10 &&
           email.substr(email.length() - 10) == "@gmail.com";
}

// ===== VECTOR TO STORE COMPLAINT CATEGORIES =====
vector<string> categories;

// ===== LOAD COMPLAINT CATEGORIES =====
void loadCategories() {
    categories.push_back("Library Issue");
    categories.push_back("Hostel Problem");
    categories.push_back("Transport Delay");
    categories.push_back("Cafeteria Food Quality");
    categories.push_back("Exam Schedule");
    categories.push_back("Classroom Cleanliness");
    categories.push_back("WiFi Connectivity");
    categories.push_back("Lab Equipment");
    categories.push_back("Faculty Behavior");
    categories.push_back("Administration Delay");
    categories.push_back("Scholarship Query");
    categories.push_back("Security Concern");
    categories.push_back("Sports Facility");
    categories.push_back("Medical Assistance");
    categories.push_back("Fee Payment Issue");
    categories.push_back("Others");
}

// ===== FUNCTION TO REGISTER A STUDENT =====
void registerStudent() {
    Student s;

    // Clear input buffer
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n--- STUDENT REGISTRATION ---\n";

    cout << "Enter Name: ";
    getline(cin, s.name);

    cout << "Enter Roll Number: ";
    getline(cin, s.roll);

    cout << "Enter Gmail: ";
    getline(cin, s.gmail);

    // Validate Gmail
    if (!validateEmail(s.gmail)) {
        cout << "Invalid Gmail! Must end with @gmail.com\n";
        return;
    }

    // Save student data to file
    ofstream file("students.txt", ios::app);
    file << s.roll << "|" << s.name << "|" << s.gmail << "\n";
    file.close();

    cout << "Student Registered Successfully!\n";
}

// ===== CHECK IF STUDENT EXISTS =====
bool studentExists(const string& roll) {
    ifstream file("students.txt");
    string line;

    // Read file line by line
    while (getline(file, line)) {
        stringstream ss(line);
        string r;
        getline(ss, r, '|');

        // If roll number found
        if (r == roll)
            return true;
    }
    return false;
}

// ===== FUNCTION TO SUBMIT COMPLAINT =====
void submitComplaint() {
    Complaint c;

    // Clear input buffer
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n--- SUBMIT COMPLAINT ---\n";

    cout << "Enter Roll Number: ";
    getline(cin, c.roll);

    // Check if student is registered
    if (!studentExists(c.roll)) {
        cout << "Student not registered!\n";
        return;
    }

    cout << "Enter Complaint ID (e.g. C001): ";
    getline(cin, c.id);

    // Display categories
    cout << "\nSelect Complaint Category:\n";
    for (size_t i = 0; i < categories.size(); i++)
        cout << i + 1 << ". " << categories[i] << endl;

    int choice;
    cout << "Enter choice: ";
    cin >> choice;

    // Clear buffer after cin
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Validate choice
    if (choice < 1 || choice > (int)categories.size()) {
        cout << "Invalid choice!\n";
        return;
    }

    // If "Others" selected, ask for custom category
    if (categories[choice - 1] == "Others") {
        cout << "Enter custom category: ";
        getline(cin, c.category);
    } else {
        c.category = categories[choice - 1];
    }

    cout << "Enter complaint details: ";
    getline(cin, c.details);

    
    c.status = "Pending";

    // Save complaint to file
    ofstream file("complaints.txt", ios::app);
    file << c.id << "|" << c.roll << "|" << c.category
         << "|" << c.details << "|" << c.status << "\n";
    file.close();

    cout << "Complaint Submitted Successfully!\n";
}

// ===== FUNCTION TO VIEW ALL COMPLAINTS =====
void viewComplaints() {
    ifstream file("complaints.txt");

    // If file does not exist
    if (!file) {
        cout << "No complaints found!\n";
        return;
    }

    // Table header
    cout << "\n===========================================================================================\n";
    cout << "| " << setw(6) << left << "ID"
         << "| " << setw(10) << left << "Roll No"
         << "| " << setw(22) << left << "Category"
         << "| " << setw(30) << left << "Details"
         << "| " << setw(10) << left << "Status" << "|\n";
    cout << "===========================================================================================\n";

    string line;

    // Read each complaint
    while (getline(file, line)) {
        stringstream ss(line);
        string id, roll, category, details, status;

        getline(ss, id, '|');
        getline(ss, roll, '|');
        getline(ss, category, '|');
        getline(ss, details, '|');
        getline(ss, status, '|');

        // Display formatted row
        cout << "| " << setw(6) << left << fitText(id, 6)
             << "| " << setw(10) << left << fitText(roll, 10)
             << "| " << setw(22) << left << fitText(category, 22)
             << "| " << setw(30) << left << fitText(details, 30)
             << "| " << setw(10) << left << fitText(status, 10)
             << "|\n";
    }

    cout << "===========================================================================================\n";
}

// ===== FUNCTION TO UPDATE COMPLAINT STATUS (ADMIN) =====
void updateStatus() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string cid, newStatus;

    cout << "Enter Complaint ID: ";
    getline(cin, cid);

    cout << "Enter New Status: ";
    getline(cin, newStatus);

    ifstream fin("complaints.txt");
    ofstream temp("temp.txt");

    string line;
    bool found = false;

    // Read all complaints
    while (getline(fin, line)) {
        stringstream ss(line);
        string id, roll, category, details, status;

        getline(ss, id, '|');
        getline(ss, roll, '|');
        getline(ss, category, '|');
        getline(ss, details, '|');
        getline(ss, status, '|');

        // If complaint ID matches, update status
        if (id == cid) {
            found = true;
            temp << id << "|" << roll << "|" << category
                 << "|" << details << "|" << newStatus << "\n";
        } else {
            temp << line << "\n";
        }
    }

    fin.close();
    temp.close();

    // Replace old file with updated file
    remove("complaints.txt");
    rename("temp.txt", "complaints.txt");

    if (found)
        cout << "Status Updated Successfully!\n";
    else
        cout << "Complaint ID Not Found!\n";
}

// ===== ADMIN LOGIN & MENU =====
void adminPortal() {
    string user, pass;

    cout << "\n--- ADMIN LOGIN ---\n";
    cout << "Username: ";
    cin >> user;

    cout << "Password: ";
    cin >> pass;

    // Admin credentials
    if (user != "misbah" || pass != "misbah123") {
        cout << "Access Denied!\n";
        return;
    }

    int choice;
    do {
        cout << "\n--- ADMIN MENU ---\n";
        cout << "1. Update Complaint Status\n";
        cout << "2. View All Complaints\n";
        cout << "3. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: updateStatus(); break;
            case 2: viewComplaints(); break;
            case 3: cout << "Logged out successfully!\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 3);
}

// ===== MAIN FUNCTION =====
int main() {
    loadCategories();  // Load complaint categories

    int choice;
    do {
        cout << "\n====== STUDENT COMPLAINT PORTAL ======\n";
        cout << "1. Register Student\n";
        cout << "2. Submit Complaint\n";
        cout << "3. View Complaints\n";
        cout << "4. Admin Login\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: registerStudent(); break;
            case 2: submitComplaint(); break;
            case 3: viewComplaints(); break;
            case 4: adminPortal(); break;
            case 5: cout << "Thank you!\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}

