#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
using namespace std;

// ========================
// COLOR DEFINITIONS
// ========================
#define RESET   "\033[0m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define RED     "\033[31m"
#define MAGENTA "\033[35m"
#define BOLD    "\033[1m"

// ========================
// Stack Implementation (Linked List)
// ========================
struct StackNode {
    int data;
    StackNode* next;
};

class Stack {
private:
    StackNode* top;
public:
    Stack() { top = NULL; }

    void push(int value) {
        StackNode* newNode = new StackNode;
        newNode->data = value;
        newNode->next = top;
        top = newNode;
    }

    bool isEmpty() {
        return (top == NULL);
    }

    void display() {
        if (isEmpty()) {
            cout << YELLOW << "No deleted student records.\n" << RESET;
            return;
        }
        cout << MAGENTA << "\nDeleted Student Roll Numbers:\n" << RESET;
        cout << "--------------------------------\n";
        StackNode* temp = top;
        while (temp != NULL) {
            cout << "Roll No: " << temp->data << endl;
            temp = temp->next;
        }
        cout << "--------------------------------\n";
    }
};

// ========================
// Queue Implementation (Linked List)
// ========================
struct Student {
    int roll;
    string name;
    string course;
    float marks;
    bool registeredForExam;
};

struct QueueNode {
    Student data;
    QueueNode* next;
};

class Queue {
private:
    QueueNode* front;
    QueueNode* rear;
public:
    Queue() { front = rear = NULL; }

    void enqueue(Student s) {
        QueueNode* newNode = new QueueNode;
        newNode->data = s;
        newNode->next = NULL;
        if (rear == NULL) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    Student dequeue() {
        Student s;
        if (front == NULL) {
            cout << RED << "No students in registration queue.\n" << RESET;
            s.roll = -1;
            return s;
        }
        QueueNode* temp = front;
        s = temp->data;
        front = front->next;
        if (front == NULL) rear = NULL;
        delete temp;
        return s;
    }

    bool isEmpty() { return (front == NULL); }

    void display() {
        if (front == NULL) {
            cout << YELLOW << "No students registered for exams.\n" << RESET;
            return;
        }
        QueueNode* temp = front;
        cout << BLUE << "\nStudents Registered for Exams:\n" << RESET;
        cout << "--------------------------------------------------\n";
        cout << left << setw(8) << "Roll"
             << setw(15) << "Name"
             << setw(15) << "Course" << endl;
        cout << "--------------------------------------------------\n";
        while (temp != NULL) {
            cout << left << setw(8) << temp->data.roll
                 << setw(15) << temp->data.name
                 << setw(15) << temp->data.course << endl;
            temp = temp->next;
        }
        cout << "--------------------------------------------------\n";
    }
};

// ========================
// University Management Class
// ========================
class UniversitySystem {
private:
    vector<Student> records;
    Stack deletedStudents;
    Queue examQueue;

public:
    // Student adds record
    void addStudent() {
        Student s;
        cout << CYAN << "\n--- Add New Student ---\n" << RESET;
        cout << "Enter Roll No: ";
        cin >> s.roll;
        cout << "Enter Name: ";
        cin >> s.name;

        cout << "Select Course (1-Engineering, 2-Arts, 3-Commerce): ";
        int opt;
        cin >> opt;
        if (opt == 1) s.course = "Engineering";
        else if (opt == 2) s.course = "Arts";
        else s.course = "Commerce";

        cout << "Enter Marks: ";
        cin >> s.marks;
        s.registeredForExam = false;
        records.push_back(s);
        cout << GREEN << "Student registered successfully.\n" << RESET;
    }

    // Display all students
    void displayAllStudents() {
        if (records.empty()) {
            cout << YELLOW << "No student records found.\n" << RESET;
            return;
        }

        cout << "\n" << BOLD << BLUE << "STUDENT RECORDS" << RESET << endl;
        cout << "--------------------------------------------------------------\n";
        cout << left << setw(6) << "Roll"
             << setw(15) << "Name"
             << setw(15) << "Course"
             << setw(10) << "Marks"
             << setw(15) << "Exam Registered" << endl;
        cout << "--------------------------------------------------------------\n";

        for (auto &r : records) {
            cout << left << setw(6) << r.roll
                 << setw(15) << r.name
                 << setw(15) << r.course
                 << setw(10) << r.marks
                 << setw(15) << (r.registeredForExam ? "Yes" : "No") << endl;
        }
        cout << "--------------------------------------------------------------\n";
    }

    // Student exam registration
    void registerForExam() {
        int roll;
        cout << CYAN << "\nEnter your Roll No to register for exam: " << RESET;
        cin >> roll;

        bool found = false;
        for (auto &r : records) {
            if (r.roll == roll) {
                found = true;
                if (!r.registeredForExam) {
                    r.registeredForExam = true;
                    examQueue.enqueue(r);
                    cout << GREEN << "Successfully registered for exam.\n" << RESET;
                } else {
                    cout << YELLOW << "Already registered for exam.\n" << RESET;
                }
                break;
            }
        }

        if (!found)
            cout << RED << "Roll number not found.\n" << RESET;
    }

    // Delete a student record
    void deleteStudent() {
        if (records.empty()) {
            cout << YELLOW << "No student records to delete.\n" << RESET;
            return;
        }

        int roll;
        cout << CYAN << "\nEnter Roll No to delete: " << RESET;
        cin >> roll;

        bool found = false;
        for (int i = 0; i < records.size(); i++) {
            if (records[i].roll == roll) {
                deletedStudents.push(roll);
                records.erase(records.begin() + i);
                found = true;
                cout << GREEN << "Student record deleted successfully.\n" << RESET;
                break;
            }
        }

        if (!found)
            cout << RED << "Record not found.\n" << RESET;
    }

    // View deleted student roll numbers
    void viewDeletedStudents() {
        deletedStudents.display();
    }

    // Admin: View students by course
    void viewByCourse() {
        string course;
        cout << CYAN << "Enter course name (Engineering / Arts / Commerce): " << RESET;
        cin >> course;

        bool found = false;
        cout << "\n" << BLUE << "Students in " << course << " Course:\n" << RESET;
        cout << "---------------------------------------------\n";
        cout << left << setw(6) << "Roll"
             << setw(15) << "Name"
             << setw(10) << "Marks"
             << setw(15) << "Exam Registered" << endl;
        cout << "---------------------------------------------\n";

        for (auto &r : records) {
            if (r.course == course) {
                found = true;
                cout << left << setw(6) << r.roll
                     << setw(15) << r.name
                     << setw(10) << r.marks
                     << setw(15) << (r.registeredForExam ? "Yes" : "No") << endl;
            }
        }

        if (!found)
            cout << YELLOW << "No students found in " << course << " course.\n" << RESET;
    }

    // Admin: Check all exam registrations
    void viewExamRegistrations() {
        examQueue.display();
    }

    // Admin: Search student by roll or name
    void searchStudent() {
        int choice;
        cout << CYAN << "Search by: 1) Roll No  2) Name: " << RESET;
        cin >> choice;

        bool found = false;
        if (choice == 1) {
            int roll;
            cout << "Enter Roll No: ";
            cin >> roll;
            for (auto &r : records) {
                if (r.roll == roll) {
                    found = true;
                    cout << GREEN << "\nRecord found:\n" << RESET;
                    cout << r.roll << "\t" << r.name << "\t"
                         << r.course << "\t" << r.marks << endl;
                }
            }
        } else {
            string name;
            cout << "Enter Name: ";
            cin >> name;
            for (auto &r : records) {
                if (r.name == name) {
                    found = true;
                    cout << GREEN << "\nRecord found:\n" << RESET;
                    cout << r.roll << "\t" << r.name << "\t"
                         << r.course << "\t" << r.marks << endl;
                }
            }
        }

        if (!found)
            cout << RED << "No matching record found.\n" << RESET;
    }
};

// ========================
// MAIN FUNCTION
// ========================
int main() {
    UniversitySystem system;
    int mainChoice, subChoice;

    do {
        cout << "\n" << MAGENTA
             << "==============================================\n"
             << "          UNIVERSITY MANAGEMENT MENU          \n"
             << "==============================================\n"
             << RESET;
        cout << "1. Student\n";
        cout << "2. Admin/Teacher\n";
        cout << "0. Exit\n";
        cout << "----------------------------------------------\n";
        cout << "Enter your choice: ";
        cin >> mainChoice;

        switch (mainChoice) {
            case 1:
                do {
                    cout << "\n" << CYAN << "--- STUDENT MENU ---\n" << RESET;
                    cout << "1. Register as Student\n";
                    cout << "2. View All Students\n";
                    cout << "3. Register for Exam\n";
                    cout << "4. Delete My Record\n";
                    cout << "0. Back\n";
                    cout << "Enter your choice: ";
                    cin >> subChoice;

                    switch (subChoice) {
                        case 1: system.addStudent(); break;
                        case 2: system.displayAllStudents(); break;
                        case 3: system.registerForExam(); break;
                        case 4: system.deleteStudent(); break;
                        case 0: break;
                        default: cout << RED << "Invalid choice.\n" << RESET;
                    }
                } while (subChoice != 0);
                break;

            case 2:
                do {
                    cout << "\n" << CYAN << "--- ADMIN/TEACHER MENU ---\n" << RESET;
                    cout << "1. View Students by Course\n";
                    cout << "2. View Exam Registrations\n";
                    cout << "3. Search Student\n";
                    cout << "4. View Deleted Students\n";
                    cout << "0. Back\n";
                    cout << "Enter your choice: ";
                    cin >> subChoice;

                    switch (subChoice) {
                        case 1: system.viewByCourse(); break;
                        case 2: system.viewExamRegistrations(); break;
                        case 3: system.searchStudent(); break;
                        case 4: system.viewDeletedStudents(); break;
                        case 0: break;
                        default: cout << RED << "Invalid choice.\n" << RESET;
                    }
                } while (subChoice != 0);
                break;

            case 0:
                cout << GREEN << "\nExiting the program. Goodbye!\n" << RESET;
                break;

            default:
                cout << RED << "Invalid choice. Try again.\n" << RESET;
        }

    } while (mainChoice != 0);

    return 0;
}
