#ifndef CAMPUS_NEXUS_TEACHER_MANAGER_H
#define CAMPUS_NEXUS_TEACHER_MANAGER_H
#include "models.h"
#include "validators.h"
#include <iostream>
#include <iomanip>
namespace campus_nexus
{
    class TeacherManager
    {
    private:
        Teacher teachers_[MAX_TEACHERS]{};
        int teacher_count_{};

    public:
        TeacherManager() = default;
        /// Add new teacher to system with full validation
        /// @return True if added successfully
        bool add_teacher()
        {
            if (teacher_count_ >= MAX_TEACHERS)
            {
                std::cout << "Error: System capacity reached (50 teachers).\n";
                return false;
            }
            Teacher t;
            while (true)
            {
                t.teacher_id = safe_get_int("Enter Teacher ID (200-9999): ");
                if (!validate_teacher_id(t.teacher_id))
                {
                    std::cout << "Error: Teacher ID must be 200-9999.\n";
                    continue;
                }
                if (search_by_id(t.teacher_id) != nullptr)
                {
                    std::cout << "Error: Teacher ID already exists.\n";
                    continue;
                }
                break;
            }
            t.name = safe_get_string("Enter Name: ");
            while (true)
            {
                t.email = safe_get_string("Enter Email: ");
                if (validate_email(t.email))
                    break;
                std::cout << "Error: Invalid email format.\n";
            }
            t.department = safe_get_string("Enter Department (CSE/ECE/EE/ME): ");
            t.specialization = safe_get_string("Enter Specialization: ");
            while (true)
            {
                t.phone = safe_get_string("Enter Phone (10 digits): ");
                if (validate_phone(t.phone))
                    break;
                std::cout << "Error: Phone must be exactly 10 digits.\n";
            }
            while (true)
            {
t.years_experience = safe_get_int("Enter Years of Experience(0-50): ");
if (validate_experience(t.years_experience)) break;
std::cout << "Error: Experience must be 0-50 years.\n";
            }
            while (true)
            {
                t.salary = safe_get_double("Enter Salary (minimum 10000): ");
                if (validate_salary(t.salary))
                    break;
                std::cout << "Error: Salary must be at least 10000.\n";
            }
t.employment_status = safe_get_string("Enter Status(Full-time/Part-time/Contract): ");
teachers_[teacher_count_++] = t;
std::cout << "\nTeacher added successfully. Total teachers: "
<< teacher_count_ << "\n\n";
return true;
        }
        /// Display all teachers in formatted table
        void display_all_teachers() const
        {
            if (teacher_count_ == 0)
            {
                std::cout << "No teachers in system.\n\n";
                return;
            }
            std::cout << "\n"
                      << std::string(130, '=') << "\n";
            std::cout << std::left << std::setw(10) << "ID"
                      << std::setw(18) << "Name"
                      << std::setw(22) << "Email"
                      << std::setw(10) << "Dept"
                      << std::setw(18) << "Specialization"
                      << std::setw(12) << "Experience"
                      << std::setw(12) << "Salary"
                      << std::setw(15) << "Status\n";
            std::cout << std::string(130, '-') << "\n";
            for (int i = 0; i < teacher_count_; ++i)
            {
                const auto &t = teachers_[i];
                std::cout << std::left << std::setw(10) << t.teacher_id
                          << std::setw(18) << t.name
                          << std::setw(22) << t.email
                          << std::setw(10) << t.department
                          << std::setw(18) << t.specialization
                          << std::setw(12) << t.years_experience
                          << std::setw(12) << t.salary
                          << std::setw(15) << t.employment_status << "\n";
            }
            std::cout << std::string(130, '=') << "\n\n";
        }
        /// Search for teacher by ID (returns pointer or nullptr)
        Teacher *search_by_id(int id)
        {
            for (int i = 0; i < teacher_count_; ++i)
            {
                if (teachers_[i].teacher_id == id)
                {
                    return &teachers_[i];
                }
            }
            return nullptr;
        }
        /// Search and display single teacher
        void search_and_display() const
        {
            int id = safe_get_int("Enter Teacher ID to search: ");
            Teacher *teacher =
                const_cast<TeacherManager *>(this)->search_by_id(id);
            if (!teacher)
            {
                std::cout << "Teacher not found.\n\n";
                return;
            }
            std::cout << "\n"
                      << std::string(80, '=') << "\n";
            std::cout << "Teacher ID: " << teacher->teacher_id << "\n"
                      << "Name: " << teacher->name << "\n"
                      << "Email: " << teacher->email << "\n"
                      << "Department: " << teacher->department << "\n"
                      << "Specialization: " << teacher->specialization << "\n"
                      << "Phone: " << teacher->phone << "\n"
                      << "Experience: " << teacher->years_experience << "years\n "
                      << "Salary: Rs. " << teacher->salary << "\n"
                      << "Status: " << teacher->employment_status << "\n"
                      << std::string(80, '=') << "\n\n";
        }
        /// Update teacher salary
        void update_salary()
        {
            int id = safe_get_int("Enter Teacher ID: ");
            Teacher *teacher = search_by_id(id);
            if (!teacher)
            {
                std::cout << "Teacher not found.\n\n";
                return;
            }
            double new_salary;
            while (true)
            {
new_salary = safe_get_double("Enter new Salary (minimum 10000):");
if (validate_salary(new_salary)) break;
std::cout << "Error: Salary must be at least 10000.\n";
            }
            teacher->salary = new_salary;
            std::cout << "Salary updated successfully.\n\n";
        }
        /// Update teacher department
        void update_department()
        {
            int id = safe_get_int("Enter Teacher ID: ");
            Teacher *teacher = search_by_id(id);
            if (!teacher)
            {
                std::cout << "Teacher not found.\n\n";
                return;
            }
            teacher->department = safe_get_string("Enter new Department: ");
            std::cout << "Department updated successfully.\n\n";
        }
        /// Display payroll summary
        void display_payroll() const
        {
            if (teacher_count_ == 0)
            {
                std::cout << "No teachers in system.\n\n";
                return;
            }
            double total_salary = 0, min_salary = teachers_[0].salary,
                   max_salary = teachers_[0].salary;
            for (int i = 0; i < teacher_count_; ++i)
            {
                total_salary += teachers_[i].salary;
                if (teachers_[i].salary < min_salary)
                    min_salary =
                        teachers_[i].salary;
                if (teachers_[i].salary > max_salary)
                    max_salary =
                        teachers_[i].salary;
            }
            double avg_salary = total_salary / teacher_count_;
            std::cout << "\n"
                      << std::string(50, '=') << "\n";
            std::cout << "PAYROLL SUMMARY\n";
            std::cout << std::string(50, '=') << "\n";
            std::cout << "Total Teachers: " << teacher_count_ << "\n";
            std::cout << "Total Monthly Salary: Rs. " << std::fixed
                      << std::setprecision(2) << total_salary << "\n";
            std::cout << "Average Salary: Rs. " << avg_salary << "\n";
            std::cout << "Minimum Salary: Rs. " << min_salary << "\n";
            std::cout << "Maximum Salary: Rs. " << max_salary << "\n";
            std::cout << std::string(50, '=') << "\n\n";
        }
        int get_teacher_count() const { return teacher_count_; }
    };
} // namespace campus_nexus
#endif
