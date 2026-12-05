#include <print>
#include <iostream>
#include <string>

#include "Patient.hpp"
#include "PatientManager.hpp"
#include "Verify.hpp"
#include "ErrorOrLogs.hpp"
#include "EnumOperation.hpp"

namespace addPatient {
	int addID;
	std::string addName;
	int addAge;
	Department addDepartment;
	std::string addDiagnosis;
	std::string addDateOfAdmission;

	int intDepartment;

	void savePatient(std::vector<Patient>& patients) {
		Status status = Status::New;

		patients.emplace_back(addID, addName, addAge, addDepartment, addDiagnosis, status, addDateOfAdmission);
		std::println("Patient added.");
		logList.emplace_back(logs::logPatientAdded);
	}

	void consentAddPatient(std::vector<Patient>& patients) {
		std::println("=== Consent add patient ===");
		std::println("ID: {}", addID);
		std::println("Name: {}", addName);
		std::println("Age: {}", addAge);
		std::println("Department: {}", enumActions::departmentToString(addDepartment));
		std::println("Diagnosis: {}", addDiagnosis);
		std::println("Status: New");
		std::println("Date of admission: {}", addDateOfAdmission);
		std::println("------------------------------");
		std::print("Add patient: write y\nCancel add patient: write n\nConsent: ");
		std::string stringConsent;
		std::getline(std::cin >> std::ws, stringConsent);

		bool boolConsent = (stringConsent == "y" || stringConsent == "Y");
		if (!boolConsent)
		{
			std::println("The patient addition was canceled.");
			logList.emplace_back(logs::logPatientAdditionCanceled);
			return;
		}

		savePatient(patients);
	}

	void setDiagnosisAndDateOfAdmission(std::vector<Patient>& patients) {
		std::print("Diagnosis: ");
		std::getline(std::cin >> std::ws, addDiagnosis);
		std::print("Date of admission: ");
		std::getline(std::cin >> std::ws, addDateOfAdmission);

		consentAddPatient(patients);
	}

	void setDepartment(std::vector<Patient>& patients) {
		do {
			std::println("\n== Set department ==");
			std::println("1) Surgery");
			std::println("2) Cardiology");
			std::println("3) Neurology");
			std::println("4) Emergency");
			std::print("Department: ");
			writeInput::writeInt(intDepartment, "Department");

			// Check if intDepartment is not between 1 and 4
			if (!verify::isValidDepartment1To4(intDepartment))
			{
				std::cerr << errors::wrongNumber1to4;
				logList.emplace_back(logs::logWrongNumber1to4);
				continue;
			}

		} while (!verify::isValidDepartment1To4(intDepartment));

		addDepartment = enumActions::intToDepartment(intDepartment);

		setDiagnosisAndDateOfAdmission(patients);
	}

	void lobby(std::vector<Patient>& patients) {
		std::println("=== Add patient ===");
		std::print("ID: ");
		writeInput::writeInt(addID, "ID");

		if (verify::isNumberZero(addID))
		{
			std::cerr << errors::IDIsZero;
			logList.emplace_back(logs::logIDIsZero);
			return;
		}

		if (verify::idExists(addID, patients))
		{
			std::cerr << errors::duplicateID;
			logList.emplace_back(logs::logDuplicateID);
			return;
		}

		std::print("Name: ");
		std::getline(std::cin >> std::ws, addName);

		if (verify::isNameTaken(addName, patients))
		{
			std::cerr << errors::nameAlredyExist;
			logList.emplace_back(logs::logNameAlredyExist);
			return;
		}

		std::print("Age: ");
		writeInput::writeInt(addAge, "Age");

		if (verify::isNumberZero(addAge))
		{
			std::cerr << errors::ageIsZero;
			logList.emplace_back(logs::logAgeIsZero);
			return;
		}

		setDepartment(patients);
	}
}

namespace editPatient {
	int chooseEditID;
	int index;
	std::string editName;
	int editAge;

	void enterEditName(std::vector<Patient>& patients) {
		std::print("Enter new name: ");
		std::getline(std::cin >> std::ws, editName);

		if (verify::isNameTaken(editName, patients))
		{
			std::cerr << errors::nameAlredyExist;
			logList.emplace_back(logs::logNameAlredyExist);
			return;
		}

		patients[index].setName(editName);
		std::println("Name updated successfully.");
		logList.emplace_back(logs::logEditNameCompleted);
	}

	void enterEditAge(std::vector<Patient>& patients) {
		std::print("Enter new age: ");
		writeInput::writeInt(editAge, "Enter new age");

		patients[index].setAge(editAge);
		std::println("Age updated successfully.");
		logList.emplace_back(logs::logEditAgeCompleted);
	}

	void editSwitch(const int choose, std::vector<Patient>& patients) {
		switch (choose)
		{
		case 1:
			enterEditName(patients);
			break;

		case 2:
			enterEditAge(patients);
			break;

		case 3:
			break;

		default:
			std::cerr << errors::wrongNumber1to3;
			logList.emplace_back(logs::logWrongNumber1to3);
			break;
		}
	}

	void lobby(std::vector<Patient>& patients) {
		std::println("=== Edit patient ===");
		std::print("ID: ");
		writeInput::writeInt(chooseEditID, "ID");
		if (!verify::idExists(chooseEditID, patients))
		{
			std::cerr << errors::IDdoesntFound;
			logList.emplace_back(logs::logIDdoesntFound);
			return;
		}

		std::println("=== Edit patient ===");
		for (size_t i = 0; i < patients.size(); i++)
		{
			if (patients[i].getID() == chooseEditID)
			{
				index = i;
				patients[i].showPatientInfo();
				std::println(" - - - - - - - - - - - - - - -");
				std::println("==============================");
			}
		}
		std::println("1) Edit name");
		std::println("2) Edit age");
		std::print("3) Back\nEdit choose: ");
		int choose;
		writeInput::writeInt(choose, "Edit choose");

		editSwitch(choose, patients);
	}
}

namespace removePatient {
	int remID;
	int patientIndex;

	void patientRem(std::vector<Patient>& patients) {
		patients.erase(patients.begin() + patientIndex);
		std::println("Patient was removed.");
		logList.emplace_back(logs::logPatientRemoved);
	}

	void showInfoPatientAndConsent(std::vector<Patient>& patients) {
		for (size_t i = 0; i < patients.size(); i++)
		{
			if (patients[i].getID() == remID)
			{
				patients[i].showPatientInfo();
				patientIndex = i;
			}
		}
		std::println("Are you sure you want to remove the current patient?");
		std::println("Write y or n");
		std::print("Consent: ");
		std::string stringConsent;
		std::getline(std::cin >> std::ws, stringConsent);

		bool boolConsent = (stringConsent == "y" || stringConsent == "Y");
		if (!boolConsent)
		{
			std::println("Patient removal was canceled.");
			logList.emplace_back(logs::logPatientRemovalCanceled);
			return;
		}

		patientRem(patients);
	}

	void lobby(std::vector<Patient>& patients) {
		std::println("=== Remove patient ===");
		std::print("Patient ID: ");
		writeInput::writeInt(remID, "Patient ID");

		if (!verify::idExists(remID, patients))
		{
			std::cerr << errors::IDdoesntFound;
			logList.emplace_back(logs::logIDdoesntFound);
			return;
		}

		showInfoPatientAndConsent(patients);
	}
}

namespace searchPatient {
	int IDSearch;
	std::string nameSearch;

	void searchID(const std::vector<Patient>& patients) {
		std::println("== Search by ID ==");
		std::print("ID: ");
		writeInput::writeInt(IDSearch, "ID");

		if (verify::isNumberZero(IDSearch))
		{
			std::cerr << errors::IDIsZero;
			logList.emplace_back(logs::logIDIsZero);
			return;
		}

		if (!verify::idExists(IDSearch, patients))
		{
			std::cerr << errors::IDdoesntFound;
			logList.emplace_back(logs::logIDdoesntFound);
			return;
		}

		for (size_t i = 0; i < patients.size(); i++)
		{
			if (patients[i].getID() == IDSearch)
			{
				patients[i].showPatientInfo();
			}
		}
	}

	void searchName(const std::vector<Patient>& patients) {
		std::println("== Search by name ==");
		std::print("Name: ");
		std::getline(std::cin >> std::ws, nameSearch);

		if (!verify::isNameTaken(nameSearch, patients))
		{
			std::cerr << errors::nameDoesntExist;
			logList.emplace_back(logs::logNameDoesntExist);
			return;
		}

		for (size_t i = 0; i < patients.size(); i++)
		{
			if (patients[i].getName() == nameSearch)
			{
				patients[i].showPatientInfo();
			}
		}
	}

	void searchSwitch(const std::vector<Patient>& patients, const int choose) {
		switch (choose)
		{
		case 1:
			searchID(patients);
			break;

		case 2:
			searchName(patients);
			break;

		case 3:
			break;

		default:
			break;
		}
	}

	void lobby(const std::vector<Patient>& patients) {
		int chooseSearchPatient;
		do {
			std::println("=== Search patient ===");
			std::println("1) By ID");
			std::println("2) By name");
			std::print("3) Back\nSearch: ");
			writeInput::writeInt(chooseSearchPatient, "Search");
		} while (chooseSearchPatient == 0 || chooseSearchPatient > 3);

		searchSwitch(patients, chooseSearchPatient);
	}
}

void showPatients(std::vector<Patient>& patients) {
	std::println("=== Show patients ===");
	if (patients.size() == 0)
	{
		std::cerr << errors::patientsVectorEmpty;
		return;
	}

	for (size_t i = 0; i < patients.size(); i++)
	{
		patients[i].showPatientInfo();
		std::println("==============================\n");
	}
}