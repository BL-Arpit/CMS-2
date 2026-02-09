// FILE 5: include/ui.h 
#ifndef CAMPUS_NEXUS_UI_H 
#define CAMPUS_NEXUS_UI_H 
 
#include "student_manager.h" 
#include "teacher_manager.h" 
#include <iostream> 
 
namespace campus_nexus { 
 
class UI { 
private: 
    StudentManager student_mgr_; 
    TeacherManager teacher_mgr_; 
 
public: 
    UI() = default; 
 
    void display_header() const { 
        std::cout << "\n"; 
        std::cout << std::string(50, '=') << "\n"; 
        std::cout << "        CAMPUS NEXUS\n"; 
        std::cout << "  College Management System\n"; 
        std::cout << std::string(50, '=') << "\n\n"; 
    } 
 
    void display_main_menu() const { 
        std::cout << "Main Menu:\n"; 
        std::cout << "1. Student Management\n"; 
        std::cout << "2. Teacher Management\n"; 
        std::cout << "3. Exit\n"; 
        std::cout << "Enter Choice (1-3): "; 
    } 
 
    void display_student_menu() const { 
        std::cout << "\n---------- Student Management ----------\n"; 
        std::cout << "1. Add New Student\n"; 
        std::cout << "2. View All Students\n"; 
        std::cout << "3. Search Student by Roll Number\n"; 
        std::cout << "4. Update Student CGPA\n"; 
        std::cout << "5. Update Student Year\n"; 
        std::cout << "6. Delete Student\n"; 
        std::cout << "7. View Top Performers (CGPA >= 8.0)\n"; 
        std::cout << "8. View System Statistics\n"; 
        std::cout << "9. Back to Main Menu\n"; 
        std::cout << "Enter Choice (1-9): "; 
    } 
 
    void display_teacher_menu() const { 
        std::cout << "\n---------- Teacher Management ----------\n"; 
        std::cout << "1. Add New Teacher\n"; 
        std::cout << "2. View All Teachers\n"; 
        std::cout << "3. Search Teacher by ID\n"; 
        std::cout << "4. Update Teacher Salary\n"; 
        std::cout << "5. Update Teacher Department\n"; 
        std::cout << "6. View Payroll Summary\n"; 
        std::cout << "7. Back to Main Menu\n"; 
        std::cout << "Enter Choice (1-7): "; 
    } 
 
    void student_menu_handler() { 
        while (true) { 
            display_student_menu(); 
            int choice = safe_get_int(""); 
             
            switch (choice) { 
                case 1: student_mgr_.add_student(); break; 
                case 2: student_mgr_.display_all_students(); break; 
                case 3: student_mgr_.search_and_display(); break; 
                case 4: student_mgr_.update_cgpa(); break; 
                case 5: student_mgr_.update_year(); break; 
                case 6: student_mgr_.delete_student(); break; 
                case 7: student_mgr_.display_toppers(); break; 
                case 8: student_mgr_.display_statistics(); break; 
                case 9: return; 
                default: std::cout << "Invalid choice. Try again.\n\n"; 
            } 
        } 
    } 
 
    void teacher_menu_handler() { 
        while (true) { 
            display_teacher_menu(); 
            int choice = safe_get_int(""); 
             
            switch (choice) { 
                case 1: teacher_mgr_.add_teacher(); break; 
                case 2: teacher_mgr_.display_all_teachers(); break; 
                case 3: teacher_mgr_.search_and_display(); break; 
                case 4: teacher_mgr_.update_salary(); break; 
                case 5: teacher_mgr_.update_department(); break; 
                case 6: teacher_mgr_.display_payroll(); break; 
                case 7: return; 
                default: std::cout << "Invalid choice. Try again.\n\n"; 
            } 
        } 
    } 
 
    void run() { 
        while (true) { 
            display_header(); 
            display_main_menu(); 
            int choice = safe_get_int(""); 
             
            switch (choice) { 
                case 1: student_menu_handler(); break; 
                case 2: teacher_menu_handler(); break; 
                case 3: 
                    std::cout << "\nThank you for using Campus Nexus. Goodbye!\n\n"; 
                    return; 
                default: 
                    std::cout << "Invalid choice. Try again.\n\n"; 
            } 
        } 
    } 
}; 
 
}  // namespace campus_nexus 
#endif