#pragma once
#include <string>

namespace writeInput {
	void writeInt(int& input, const std::string& message);
}

namespace verify {
	bool isNumberZero(const int integer);

	bool idExists(const int checkID, const std::vector<Patient>& patients);

	bool isNameTaken(const std::string& checkName, const std::vector<Patient>& patients);

	bool ageExist(const int checkAge, std::vector<Patient>& patients);

	bool isValidDepartment1To4(const int& intValid);
}