#include <iostream>
#include <print>

#include "Version.hpp"
#include "Patient.hpp"
#include "Verify.hpp"
#include "ErrorOrLogs.hpp"
#include "PatientManager.hpp"
#include "Filter.hpp"

std::vector<Patient> patients;

bool isProgramRunning = true;

void mainSwitch(const int& switchChoose) {
	switch (switchChoose)
	{
	case 1:
		addPatient::lobby(patients);
		break;

	case 2:
		showPatients(patients);
		break;

	case 3:
		editPatient::lobby(patients);
		break;

	case 4:
		removePatient::lobby(patients);
		break;

	case 5:
		searchPatient::lobby(patients);
		break;

	case 6:
		filter::filterLobby(patients);
		break;

	case 7:
		std::println("This feature is not yet available.");
		break;

	case 8:
		std::println("This feature is not yet available.");
		break;

	case 9:
		std::println("This feature is not yet available.");
		break;

	case 10:
		std::println("This feature is not yet available.");
		break;

	case 11:
		std::println("This feature is not yet available.");
		break;

	case 12:
		std::println("This feature is not yet available.");
		break;

	case 13:
		std::println("This feature is not yet available.");
		break;

	case 14:
		std::println("This feature is not yet available.");
		break;

	case 15:
		isProgramRunning = false;
		break;

	default:
		std::cerr << errors::wrongNumber1to15;
		logList.emplace_back(logs::logWrongNumber1to15);
		break;
	}
}

int main()
{
	while (isProgramRunning)
	{
		std::println("\n==== Hospital management v{} ====", appVersion);
		std::println("1) Add patient");
		std::println("2) Show patients");
		std::println("3) Edit patient");
		std::println("4) Remove patient");
		std::println("5) Search patient");
		std::println("6) Filter patients");
		std::print("15) Exit\nChoose: ");
		int choose;
		writeInput::writeInt(choose, "Choose");

		mainSwitch(choose);
	}

	if (!isProgramRunning)
	{
		return 0;
	}
}