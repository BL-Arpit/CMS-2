#ifndef CAMPUS_NEXUS_VALIDATORS_H
#define CAMPUS_NEXUS_VALIDATORS_H
#include "models.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>
#include <string>
namespace campus_nexus {
	// ============== STRING UTILITIES ==============
	/// Trim leading and trailing whitespace from string
	/// @param s Input string
	/// @return Trimmed string
	inline std::string trim(std::string s) {
		auto not_space = [](unsigned char ch) { return !std::isspace(ch); };
		s.erase(s.begin(), std::find_if(s.begin(), s.end(), not_space));
		s.erase(std::find_if(s.rbegin(), s.rend(), not_space).base(), s.end());
		return s;
	}
	/// Check if string contains only digits
	/// @param s Input string
	/// @return True if all characters are digits
	inline bool is_digits(const std::string& s) {
		return !s.empty() && std::all_of(s.begin(), s.end(),
			[](unsigned char c) { return std::isdigit(c); });
	}
	// ============== RANGE VALIDATORS ==============
	/// Validate student roll number (100-9999)
	inline bool validate_roll_number(int roll) {
		return roll >= MIN_ROLL && roll <= MAX_ROLL;
	}
	/// Validate teacher ID (200-9999)
	inline bool validate_teacher_id(int id) {
		return id >= MIN_TEACHER_ID && id <= MAX_TEACHER_ID;
	}
	/// Validate CGPA (0.0-10.0)
	inline bool validate_cgpa(double cgpa) {
		return cgpa >= MIN_CGPA && cgpa <= MAX_CGPA;
	}
	/// Validate academic year (1-4)
	inline bool validate_year(int year) {
		return year >= MIN_YEAR && year <= MAX_YEAR;
	}
	/// Validate teacher salary (minimum 10000)
	inline bool validate_salary(double salary) {
		return salary >= MIN_SALARY;
	}
	/// Validate teaching experience (0-50 years)
	inline bool validate_experience(int years) {
		return years >= MIN_EXPERIENCE && years <= MAX_EXPERIENCE;
	}
	/// Validate phone number (exactly 10 digits)
	inline bool validate_phone(const std::string& phone) {
		return phone.size() == PHONE_DIGITS && is_digits(phone);
	}
	/// Validate email format (must contain @ and .)
	inline bool validate_email(const std::string& email) {
		size_t at = email.find('@');
		if (at == std::string::npos || at == 0 || at + 1 >= email.size())
			return false;
		return email.find('.', at + 1) != std::string::npos;
	}
	// ============== INPUT UTILITIES ==============
	/// Clear input buffer after failed read
	inline void clear_bad_input() {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}
	/// Safely read integer from user with validation
	/// @param prompt User prompt string
	/// @return Valid integer input
	inline int safe_get_int(const std::string& prompt) {
		while (true) {
			std::cout << prompt;
			int value{};
			if (std::cin >> value) {
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
					'\n');
				return value;
			}
			std::cout << "Error: Please enter a valid integer.\n";
			clear_bad_input();
		}
	}
	/// Safely read double from user with validation
	/// @param prompt User prompt string
	/// @return Valid double input
	inline double safe_get_double(const std::string& prompt) {
		while (true) {
			std::cout << prompt;
			double value{};
			if (std::cin >> value) {
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
					'\n');
				return value;
			}
			std::cout << "Error: Please enter a valid number.\n";
			clear_bad_input();
		}
	}
	/// Safely read non-empty string from user
	/// @param prompt User prompt string
	/// @return Non-empty trimmed string
	inline std::string safe_get_string(const std::string& prompt) {
		while (true) {
			std::cout << prompt;
			std::string s;
			std::getline(std::cin, s);
			s = trim(s);
			if (!s.empty()) return s;
			std::cout << "Error: Input cannot be empty.\n";
		}
	}
	/// Get yes/no confirmation from user
	/// @param prompt Confirmation prompt
	/// @return True if 'y', False if 'n'
	inline bool get_yes_no(const std::string& prompt) {
		while (true) {
			std::cout << prompt << " (y/n): ";
			std::string s;
			std::getline(std::cin, s);
			s = trim(s);
			if (s == "y" || s == "Y") return true;
			if (s == "n" || s == "N") return false;
			std::cout << "Error: Enter 'y' or 'n'.\n";
		}
	}
} // namespace campus_nexus
#endif