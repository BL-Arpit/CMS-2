#include "models.h"
#include "student_manager.h"
#include "teacher_manager.h"
#include "file_operations.h"
#include "analytics.h"
#include "validator_tests.h"
#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <limits>

using namespace std;

// Forward declarations
void main_menu();
void student_menu(StudentManager& sm, TeacherManager& tm);
void teacher_menu(TeacherManager& tm, StudentManager& sm);
void reports_menu(StudentManager& sm, TeacherManager& tm);

// ===== MAIN MENU =====
void main_menu() {
    cout << "\n" << string(60, '=') << "\n";
    cout << "     CAMPUS NEXUS - College Management System\n";
    cout << string(60, '=') << "\n";
    cout << "1. Student Management\n";
    cout << "2. Teacher Management\n";
    cout << "3. Reports & Analytics\n";
    cout << "4. Data Management\n";
    cout << "5. Run Validator Tests\n";
    cout << "6. Exit\n";
    cout << "Choose option (1-6): ";
}

// ===== STUDENT MENU =====
void student_menu(StudentManager& sm, TeacherManager& tm) {
    int choice;
    while (true) {
        cout << "\n" << string(50, '-') << "\n";
        cout << "       STUDENT MANAGEMENT\n";
        cout << string(50, '-') << "\n";
        cout << "1. Add New Student\n";
        cout << "2. View All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Filter Students\n";
        cout << "7. Sort Students\n";
        cout << "8. Back to Main Menu\n";
        cout << "Choose option (1-8): ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // flush leftover newline

        switch (choice) {
        case 1:
            sm.add_student();
            break;
        case 2:
            sm.display_all();
            break;
        case 3: {
            cout << "\nSearch by:\n";
            cout << "1. Roll Number\n";
            cout << "2. Email\n";
            cout << "3. Name\n";
            cout << "Choose: ";
            int search_choice;
            cin >> search_choice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (search_choice == 1) {
                int roll;
                cout << "Enter roll number: ";
                cin >> roll;
                Student* found = sm.search_by_roll(roll);
                if (found) {
                    found->display();
                }
                else {
                    cout << "❌ Student not found!\n";
                }
            }
            else if (search_choice == 2) {
                string email;
                cout << "Enter email: ";
                getline(cin, email);
                Student* found = sm.search_by_email(email);
                if (found) {
                    found->display();
                }
                else {
                    cout << "❌ Student not found!\n";
                }
            }
            else if (search_choice == 3) {
                string name;
                cout << "Enter name (partial): ";
                getline(cin, name);
                auto results = sm.search_by_name(name);
                if (results.empty()) {
                    cout << "❌ No students found!\n";
                }
                else {
                    cout << "\nFound " << results.size() << " student(s):\n";
                    for (auto s : results) s->display();
                }
            }
            break;
        }
        case 4:
            sm.update_student();
            break;
        case 5:
            sm.delete_student();
            break;
        case 6: {
            cout << "\nFilter by:\n";
            cout << "1. Department\n";
            cout << "2. Year\n";
            cout << "Choose: ";
            int filter_choice;
            cin >> filter_choice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (filter_choice == 1) {
                string dept;
                cout << "Enter department (CSE/ECE/EE/ME): ";
                getline(cin, dept);
                sm.filter_by_department(dept);
            }
            else if (filter_choice == 2) {
                int year;
                cout << "Enter year (1-4): ";
                cin >> year;
                sm.filter_by_year(year);
            }
            break;
        }
        case 7: {
            cout << "\nSort by:\n";
            cout << "1. CGPA (Highest First)\n";
            cout << "2. Name (A-Z)\n";
            cout << "Choose: ";
            int sort_choice;
            cin >> sort_choice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (sort_choice == 1) {
                sm.sort_by_cgpa();
            }
            else if (sort_choice == 2) {
                sm.sort_by_name();
            }
            break;
        }
        case 8:
            return;
        default:
            cout << "❌ Invalid option!\n";
        }
    }
}

// ===== TEACHER MENU =====
void teacher_menu(TeacherManager& tm, StudentManager& sm) {
    int choice;
    while (true) {
        cout << "\n" << string(50, '-') << "\n";
        cout << "       TEACHER MANAGEMENT\n";
        cout << string(50, '-') << "\n";
        cout << "1. Add New Teacher\n";
        cout << "2. View All Teachers\n";
        cout << "3. Search Teacher\n";
        cout << "4. Update Teacher\n";
        cout << "5. Delete Teacher\n";
        cout << "6. Filter by Department\n";
        cout << "7. Back to Main Menu\n";
        cout << "Choose option (1-7): ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // flush leftover newline

        switch (choice) {
        case 1:
            tm.add_teacher();
            break;
        case 2:
            tm.display_all();
            break;
        case 3: {
            cout << "\nSearch by:\n";
            cout << "1. Teacher ID\n";
            cout << "2. Email\n";
            cout << "3. Name\n";
            cout << "Choose: ";
            int search_choice;
            cin >> search_choice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (search_choice == 1) {
                int id;
                cout << "Enter teacher ID: ";
                cin >> id;
                Teacher* found = tm.search_by_id(id);
                if (found) {
                    found->display();
                }
                else {
                    cout << "❌ Teacher not found!\n";
                }
            }
            else if (search_choice == 2) {
                string email;
                cout << "Enter email: ";
                getline(cin, email);
                Teacher* found = tm.search_by_email(email);
                if (found) {
                    found->display();
                }
                else {
                    cout << "❌ Teacher not found!\n";
                }
            }
            else if (search_choice == 3) {
                string name;
                cout << "Enter name (partial): ";
                getline(cin, name);
                auto results = tm.search_by_name(name);
                if (results.empty()) {
                    cout << "❌ No teachers found!\n";
                }
                else {
                    cout << "\nFound " << results.size() << " teacher(s):\n";
                    for (auto t : results) t->display();
                }
            }
            break;
        }
        case 4:
            tm.update_teacher();
            break;
        case 5:
            tm.delete_teacher();
            break;
        case 6: {
            string dept;
            cout << "Enter department (CSE/ECE/EE/ME): ";
            getline(cin, dept);
            tm.filter_by_department(dept);
            break;
        }
        case 7:
            return;
        default:
            cout << "❌ Invalid option!\n";
        }
    }
}

// ===== REPORTS MENU (uses Analytics) =====
void reports_menu(StudentManager& sm, TeacherManager& tm) {
    int choice;
    while (true) {
        cout << "\n" << string(50, '-') << "\n";
        cout << "       REPORTS & ANALYTICS\n";
        cout << string(50, '-') << "\n";
        cout << "1. Student Statistics (Basic)\n";
        cout << "2. Teacher Statistics (Basic)\n";
        cout << "3. System Overview (Basic)\n";
        cout << "4. Top Student\n";
        cout << "5. Highest Paid Teacher\n";
        cout << "6. Back to Main Menu\n";
        cout << "Choose option (1-6): ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            Analytics::student_basic_report(sm);
            break;
        case 2:
            Analytics::teacher_basic_report(tm);
            break;
        case 3:
            Analytics::system_overview(sm, tm);
            break;
        case 4: {
            Student* top = sm.find_top_student();
            if (top) {
                cout << "\n" << string(60, '=') << "\n";
                cout << "         TOP STUDENT\n";
                cout << string(60, '=') << "\n";
                top->display();
            }
            else {
                cout << "⚠ No students in system.\n";
            }
            break;
        }
        case 5: {
            Teacher* highest = tm.find_highest_paid();
            if (highest) {
                cout << "\n" << string(60, '=') << "\n";
                cout << "         HIGHEST PAID TEACHER\n";
                cout << string(60, '=') << "\n";
                highest->display();
            }
            else {
                cout << "⚠ No teachers in system.\n";
            }
            break;
        }
        case 6:
            return;
        default:
            cout << "❌ Invalid option!\n";
        }
    }
}

// ===== MAIN FUNCTION =====
int main() {
    StudentManager student_manager;
    TeacherManager teacher_manager;

    cout << "\n📂 Loading data...\n";
    FileOperations::load_students(student_manager, "students.txt");
    FileOperations::load_teachers(teacher_manager, "teachers.txt");

    int choice;
    bool running = true;

    while (running) {
        main_menu();
        cin >> choice;

        switch (choice) {
        case 1:
            student_menu(student_manager, teacher_manager);
            break;
        case 2:
            teacher_menu(teacher_manager, student_manager);
            break;
        case 3:
            reports_menu(student_manager, teacher_manager);
            break;
        case 4: {
            cout << "\n" << string(40, '=') << "\n";
            cout << "       DATA MANAGEMENT\n";
            cout << string(40, '=') << "\n";
            cout << "1. Save All Data\n";
            cout << "2. Export Student Report\n";
            cout << "3. Back to Main Menu\n";
            cout << "Choose: ";
            int sub_choice;
            cin >> sub_choice;
            cin.ignore();

            if (sub_choice == 1) {
                FileOperations::save_students(student_manager, "students.txt");
                FileOperations::save_teachers(teacher_manager, "teachers.txt");
            }
            else if (sub_choice == 2) {
                FileOperations::export_student_report(student_manager, "report.txt");
            }
            break;
        }
        case 5: {
            cout << "\n💾 Saving data before exit...\n";
            FileOperations::save_students(student_manager, "students.txt");
            FileOperations::save_teachers(teacher_manager, "teachers.txt");
            cout << "\n👋 Thank you for using Campus Nexus!\n";
            cout << "Goodbye!\n\n";
            running = false;
            break;
        }
        default:
            cout << "❌ Invalid option!\n";
        }
    }

    return 0;
}
