#ifndef CAMPUS_NEXUS_STUDENT_MANAGER_H 
#define CAMPUS_NEXUS_STUDENT_MANAGER_H 
 
#include "models.h" 
#include "validators.h" 
#include <iostream> 
#include <iomanip> 
 
namespace campus_nexus { 
 
class StudentManager { 
private: 
    Student students_[MAX_STUDENTS]{}; 
    int student_count_{}; 
 
public: 
    StudentManager() = default; 
 
    /// Add new student to system with full validation 
    /// @return True if added successfully 
    bool add_student() { 
        if (student_count_ >= MAX_STUDENTS) { 
            std::cout << "Error: System capacity reached (100 students).\n"; 
            return false; 
        } 
 
        Student s; 
        while (true) { 
            s.roll_number = safe_get_int("Enter Roll Number (100-9999): "); 
            if (!validate_roll_number(s.roll_number)) { 
                std::cout << "Error: Roll number must be 100-9999.\n"; 
                continue; 
            } 
            if (search_by_roll(s.roll_number) != nullptr) { 
                std::cout << "Error: Roll number already exists.\n"; 
                continue; 
            } 
            break; 
        } 
 
        s.name = safe_get_string("Enter Name: "); 
 
        while (true) { 
            s.email = safe_get_string("Enter Email: "); 
            if (validate_email(s.email)) break; 
            std::cout <<  " Error: Invalid email format (must contain @ and domain).\n"; 
        } 
 
        s.department = safe_get_string("Enter Department (CSE/ECE/EE/ME): "); 
 
        while (true) { 
            s.cgpa = safe_get_double("Enter CGPA (0.0-10.0): "); 
            if (validate_cgpa(s.cgpa)) break; 
            std::cout << "Error: CGPA must be between 0.0 and 10.0.\n"; 
        } 
 
        while (true) { 
            s.phone = safe_get_string("Enter Phone (10 digits): "); 
            if (validate_phone(s.phone)) break; 
            std::cout << "Error: Phone must be exactly 10 digits.\n"; 
        } 
 
        while (true) { 
            s.year = safe_get_int("Enter Year (1-4): "); 
            if (validate_year(s.year)) break; 
            std::cout << "Error: Year must be 1-4.\n"; 
        } 
 
        s.status = safe_get_string("Enter Status (Active/Inactive/Graduated/Placed): "); 
 
        students_[student_count_++] = s; 
        std::cout << "\nStudent added successfully. Total students: "  
                  << student_count_ << "\n\n"; 
        return true; 
    } 
 
    /// Display all students in formatted table 
    void display_all_students() const { 
        if (student_count_ == 0) { 
            std::cout << "No students in system.\n\n"; 
            return; 
        } 
 
        std::cout << "\n" << std::string(120, '=') << "\n"; 
        std::cout << std::left << std::setw(10) << "Roll" 
                  << std::setw(20) << "Name" 
                  << std::setw(25) << "Email" 
                  << std::setw(12) << "Dept" 
                  << std::setw(8) << "CGPA" 
                  << std::setw(8) << "Year" 
                  << std::setw(15) << "Status\n"; 
        std::cout << std::string(120, '-') << "\n"; 
 
        for (int i = 0; i < student_count_; ++i) { 
            const auto& s = students_[i]; 
            std::cout << std::left << std::setw(10) << s.roll_number 
                      << std::setw(20) << s.name 
                      << std::setw(25) << s.email 
                      << std::setw(12) << s.department 
                      << std::setw(8) << s.cgpa 
                      << std::setw(8) << s.year 
                      << std::setw(15) << s.status << "\n"; 
        } 
        std::cout << std::string(120, '=') << "\n\n"; 
    } 
 
    /// Search for student by roll number (returns pointer or nullptr) 
    /// @param roll Student roll number 
    /// @return Pointer to student if found, nullptr otherwise 
    Student* search_by_roll(int roll) { 
        for (int i = 0; i < student_count_; ++i) { 
            if (students_[i].roll_number == roll) { 
                return &students_[i]; 
            } 
        } 
        return nullptr; 
    } 
 
    /// Search and display single student 
    void search_and_display() const { 
        int roll = safe_get_int("Enter Roll Number to search: "); 
        Student* student = 
const_cast<StudentManager*>(this)->search_by_roll(roll); 
         
        if (!student) { 
            std::cout << "Student not found.\n\n"; 
            return; 
        } 
 
        std::cout << "\n" << std::string(80, '=') << "\n"; 
        std::cout << "Roll Number: " << student->roll_number << "\n" 
                  << "Name: " << student->name << "\n" 
                  << "Email: " << student->email << "\n" 
                  << "Department: " << student->department << "\n" 
                  << "CGPA: " << student->cgpa << "\n" 
                  << "Year: " << student->year << "\n" 
                  << "Status: " << student->status << "\n" 
                  << "Phone: " << student->phone << "\n" 
                  << std::string(80, '=') << "\n\n"; 
    } 
 
    /// Update student CGPA 
    void update_cgpa() { 
        int roll = safe_get_int("Enter Roll Number: "); 
        Student* student = search_by_roll(roll); 
         
        if (!student) { 
            std::cout << "Student not found.\n\n"; 
            return; 
        } 
 
        double new_cgpa; 
        while (true) { 
            new_cgpa = safe_get_double("Enter new CGPA (0.0-10.0): "); 
            if (validate_cgpa(new_cgpa)) break; 
            std::cout << "Error: CGPA must be between 0.0 and 10.0.\n"; 
        } 
 
        student->cgpa = new_cgpa; 
        std::cout << "CGPA updated successfully.\n\n"; 
    } 
 
    /// Update student academic year 
    void update_year() { 
        int roll = safe_get_int("Enter Roll Number: "); 
        Student* student = search_by_roll(roll); 
         
        if (!student) { 
            std::cout << "Student not found.\n\n"; 
            return; 
        } 
 
        int new_year; 
        while (true) { 
            new_year = safe_get_int("Enter new Year (1-4): "); 
            if (validate_year(new_year)) break; 
            std::cout << "Error: Year must be 1-4.\n"; 
        } 
 
        student->year = new_year; 
        std::cout << "Year updated successfully.\n\n"; 
    } 
 
    /// Delete student by roll number 
    void delete_student() { 
        int roll = safe_get_int("Enter Roll Number to delete: "); 
         
        int index = -1; 
        for (int i = 0; i < student_count_; ++i) { 
            if (students_[i].roll_number == roll) { 
                index = i; 
                break; 
            } 
        } 
 
        if (index == -1) { 
            std::cout << "Student not found.\n\n"; 
            return; 
        } 
 
        if (!get_yes_no("Are you sure?")) { 
            std::cout << "Deletion cancelled.\n\n"; 
            return; 
        } 
 
        for (int i = index; i < student_count_ - 1; ++i) { 
            students_[i] = students_[i + 1]; 
        } 
        student_count_--; 
        std::cout << "Student deleted successfully.\n\n"; 
    } 
 
    /// Display top performers (CGPA >= 8.0) 
    void display_toppers() const { 
        std::cout << "\n" << std::string(90, '=') << "\n"; 
        std::cout << "TOP PERFORMERS (CGPA >= 8.0)\n"; 
        std::cout << std::string(90, '=') << "\n"; 
 
        int count = 0; 
        for (int i = 0; i < student_count_; ++i) { 
            if (students_[i].cgpa >= 8.0) { 
                std::cout << std::left << std::setw(10) << 
students_[i].roll_number 
                          << std::setw(20) << students_[i].name 
                          << std::setw(10) << students_[i].cgpa << "\n"; 
                count++; 
            } 
        } 
 
        if (count == 0) { 
            std::cout << "No toppers found.\n"; 
        } 
        std::cout << std::string(90, '=') << "\n\n"; 
    } 
 
    /// Display system statistics 
    void display_statistics() const { 
        if (student_count_ == 0) { 
            std::cout << "No students in system.\n\n"; 
            return; 
        } 
 
        double total_cgpa = 0; 
        double max_cgpa = students_[0].cgpa; 
        int max_roll = students_[0].roll_number; 
        int year_count[5] = {0}; 
 
        for (int i = 0; i < student_count_; ++i) { 
            total_cgpa += students_[i].cgpa; 
            if (students_[i].cgpa > max_cgpa) { 
                max_cgpa = students_[i].cgpa; 
                max_roll = students_[i].roll_number; 
            } 
            year_count[students_[i].year]++; 
        } 
 
        double avg_cgpa = total_cgpa / student_count_; 
 
        std::cout << "\n" << std::string(50, '=') << "\n"; 
        std::cout << "SYSTEM STATISTICS\n"; 
        std::cout << std::string(50, '=') << "\n"; 
        std::cout << "Total Students: " << student_count_ << "\n"; 
        std::cout << "Average CGPA: " << std::fixed << std::setprecision(2)  
                  << avg_cgpa << "\n"; 
        std::cout << "Highest CGPA: " << max_cgpa  
                  << " (Roll: " << max_roll << ")\n"; 
        std::cout << "\nYear-wise Distribution:\n"; 
        for (int i = 1; i <= 4; ++i) { 
            std::cout << "  Year " << i << ": " << year_count[i] << " students\n"; 
        } 
        std::cout << std::string(50, '=') << "\n\n"; 
    } 
 
    int get_student_count() const { return student_count_; } 
}; 
 
}  // namespace campus_nexus 
 
#endif