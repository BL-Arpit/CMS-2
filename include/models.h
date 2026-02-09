
#ifndef CAMPUS_NEXUS_MODELS_H
#define CAMPUS_NEXUS_MODELS_H

#include <string>
namespace campus_nexus
{

    inline constexpr int MAX_STUDENTS = 100;
    inline constexpr int MAX_TEACHERS = 50;
    inline constexpr int MIN_ROLL = 100, MAX_ROLL = 9999;
    inline constexpr int MIN_TEACHER_ID = 200, MAX_TEACHER_ID = 9999;
    inline constexpr double MIN_CGPA = 0.0, MAX_CGPA = 10.0;
    inline constexpr int MIN_YEAR = 1, MAX_YEAR = 4;
    inline constexpr int PHONE_DIGITS = 10;
    inline constexpr double MIN_SALARY = 10000.0;
    inline constexpr int MIN_EXPERIENCE = 0, MAX_EXPERIENCE = 50;

    struct Student
    {
        int roll_number{};
        std::string name, email, department, phone, status;
        double cgpa{};
        int year{};
    };

    struct Teacher
    {
        int teacher_id{};
        std::string name, email, department, specialization, phone,
            employment_status;
        int years_experience{};
        double salary{};
    };
} // namespace campus_nexus
#endif