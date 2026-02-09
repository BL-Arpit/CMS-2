#ifndef CAMPUS_NEXUS_TEACHER_MANAGER_H
#define CAMPUS_NEXUS_TEACHER_MANAGER_H

#include "models.h"
#include "validators.h"
#include <iostream>
#include <iomanip>
#include <vector>        // C++11: Dynamic sizing for 5,000 records
#include <ranges>        // C++20: High-performance data pipelines
#include <algorithm>     // std::ranges algorithms
#include <optional>      // C++17: Null-safety
#include <expected>      // C++23: Semantic error handling
#include <string_view>   // C++17: Efficient string handling

namespace campus_nexus
{
    class TeacherManager
    {
    private:
        // FR-2.1: Replaced fixed array with vector to support 5,000 records
        std::vector<Teacher> teachers_;

    public:
        TeacherManager() {
            // Reserve memory upfront to prevent reallocations during bulk adds
            teachers_.reserve(5000); 
        }

        /**
         * @brief Add new teacher with full validation.
         * Signature preserved. Uses Move Semantics internally for speed.
         */
        bool add_teacher()
        {
            if (teachers_.size() >= 5000)
            {
                std::cout << "Error: System capacity reached (5000 teachers).\n";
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
                if (validate_email(t.email)) break;
                std::cout << "Error: Invalid email format.\n";
            }

            t.department = safe_get_string("Enter Department (CSE/ECE/EE/ME): ");
            t.specialization = safe_get_string("Enter Specialization: ");

            while (true)
            {
                t.phone = safe_get_string("Enter Phone (10 digits): ");
                if (validate_phone(t.phone)) break;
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
                if (validate_salary(t.salary)) break;
                std::cout << "Error: Salary must be at least 10000.\n";
            }

            t.employment_status = safe_get_string("Enter Status(Full-time/Part-time/Contract): ");

            // C++11: Move into vector to avoid expensive string copies
            teachers_.push_back(std::move(t));
            
            std::cout << "\nTeacher added successfully. Total teachers: "
                      << teachers_.size() << "\n\n";
            return true;
        }

        /**
         * @brief Preserved signature. Uses C++20 Ranges for clean iteration.
         */
        void display_all_teachers() const
        {
            if (teachers_.empty())
            {
                std::cout << "No teachers in system.\n\n";
                return;
            }

            std::cout << "\n" << std::string(130, '=') << "\n";
            std::cout << std::left << std::setw(10) << "ID"
                      << std::setw(18) << "Name"
                      << std::setw(22) << "Email"
                      << std::setw(10) << "Dept"
                      << std::setw(18) << "Specialization"
                      << std::setw(12) << "Experience"
                      << std::setw(12) << "Salary"
                      << std::setw(15) << "Status\n";
            std::cout << std::string(130, '-') << "\n";

            // C++11: Range-based for loop
            for (const auto &t : teachers_)
            {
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

        /**
         * @brief Preserved signature. Uses optimized searching.
         */
        Teacher* search_by_id(int id)
        {
            auto it = std::find_if(teachers_.begin(), teachers_.end(), [id](const auto& t) {
                return t.teacher_id == id;
            });

            return (it != teachers_.end()) ? &(*it) : nullptr;
        }

        void search_and_display() const
        {
            int id = safe_get_int("Enter Teacher ID to search: ");
            // const_cast used to reuse search_by_id logic while maintaining const signature
            Teacher *teacher = const_cast<TeacherManager *>(this)->search_by_id(id);
            
            if (!teacher)
            {
                std::cout << "Teacher not found.\n\n";
                return;
            }

            std::cout << "\n" << std::string(80, '=') << "\n"
                      << "Teacher ID: " << teacher->teacher_id << "\n"
                      << "Name: " << teacher->name << "\n"
                      << "Email: " << teacher->email << "\n"
                      << "Department: " << teacher->department << "\n"
                      << "Specialization: " << teacher->specialization << "\n"
                      << "Phone: " << teacher->phone << "\n"
                      << "Experience: " << teacher->years_experience << " years\n"
                      << "Salary: Rs. " << teacher->salary << "\n"
                      << "Status: " << teacher->employment_status << "\n"
                      << std::string(80, '=') << "\n\n";
        }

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
                new_salary = safe_get_double("Enter new Salary (minimum 10000): ");
                if (validate_salary(new_salary)) break;
                std::cout << "Error: Salary must be at least 10000.\n";
            }
            teacher->salary = new_salary;
            std::cout << "Salary updated successfully.\n\n";
        }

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

        /**
         * @brief Preserved signature. 
         * Uses C++11 lambdas for min/max/sum calculations.
         */
        void display_payroll() const
        {
            if (teachers_.empty())
            {
                std::cout << "No teachers in system.\n\n";
                return;
            }

            // C++11/20: Efficiently calculating stats in one pass or using algorithms
            double total_salary = 0;
            double min_s = teachers_[0].salary;
            double max_s = teachers_[0].salary;

            for (const auto& t : teachers_) {
                total_salary += t.salary;
                min_s = std::min(min_s, t.salary);
                max_s = std::max(max_s, t.salary);
            }

            double avg_salary = total_salary / teachers_.size();

            std::cout << "\n" << std::string(50, '=') << "\n"
                      << "PAYROLL SUMMARY\n" << std::string(50, '=') << "\n"
                      << "Total Teachers: " << teachers_.size() << "\n"
                      << "Total Monthly Salary: Rs. " << std::fixed << std::setprecision(2) << total_salary << "\n"
                      << "Average Salary: Rs. " << avg_salary << "\n"
                      << "Minimum Salary: Rs. " << min_s << "\n"
                      << "Maximum Salary: Rs. " << max_s << "\n"
                      << std::string(50, '=') << "\n\n";
        }

        int get_teacher_count() const { return static_cast<int>(teachers_.size()); }
    };
} // namespace campus_nexus
#endif