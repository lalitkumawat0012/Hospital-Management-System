#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

struct Patient {
    int id;
    string name;
    int age;
    string gender;
    string phone;
    string diagnosis;
    string doctor;
    bool admitted;
};

class HospitalManagementSystem {
private:
    vector<Patient> patients;
    bool inputClosed;

    string readLine(const string& prompt) {
        string value;
        cout << prompt;
        if (!getline(cin, value)) {
            inputClosed = true;
            return "";
        }
        return value;
    }

    string readRequiredLine(const string& prompt) {
        while (!inputClosed) {
            string value = readLine(prompt);
            if (inputClosed) {
                return "";
            }
            if (!value.empty()) {
                return value;
            }
            cout << "This field cannot be empty. Please try again.\n";
        }
        return "";
    }

    int readInteger(const string& prompt, int minimum, int maximum) {
        while (!inputClosed) {
            string value = readLine(prompt);
            if (inputClosed) {
                return minimum - 1;
            }

            try {
                size_t parsedLength = 0;
                int number = stoi(value, &parsedLength);
                while (parsedLength < value.length() &&
                       isspace(static_cast<unsigned char>(value[parsedLength]))) {
                    ++parsedLength;
                }

                if (parsedLength == value.length() &&
                    number >= minimum && number <= maximum) {
                    return number;
                }
            } catch (...) {
                // Invalid input is reported below.
            }
            cout << "Enter a whole number from " << minimum << " to "
                 << maximum << ".\n";
        }
        return minimum - 1;
    }

    string toLower(string value) const {
        for (size_t i = 0; i < value.length(); ++i) {
            value[i] = static_cast<char>(
                tolower(static_cast<unsigned char>(value[i])));
        }
        return value;
    }

    Patient* findById(int id) {
        for (size_t i = 0; i < patients.size(); ++i) {
            if (patients[i].id == id) {
                return &patients[i];
            }
        }
        return NULL;
    }

    Patient* findByName(const string& name) {
        string searchName = toLower(name);
        for (size_t i = 0; i < patients.size(); ++i) {
            if (toLower(patients[i].name) == searchName) {
                return &patients[i];
            }
        }
        return NULL;
    }

    void printPatient(const Patient* patient) const {
        cout << "\nPatient ID : " << patient->id
             << "\nName       : " << patient->name
             << "\nAge        : " << patient->age
             << "\nGender     : " << patient->gender
             << "\nPhone      : " << patient->phone
             << "\nDiagnosis  : " << patient->diagnosis
             << "\nDoctor     : " << patient->doctor
             << "\nStatus     : " << (patient->admitted ? "Admitted" : "Discharged")
             << "\n";
    }

    void printTableHeader() const {
        cout << "\n" << "ID" << "\t" << "Name" << "\t\t" << "Age"
             << "\t" << "Diagnosis" << "\t\t" << "Doctor"
             << "\t\t" << "Status\n";
        cout << "----------------------------------------------------------------------------"
                "----------------\n";
    }

    void printPatientRow(const Patient* patient) const {
        cout << patient->id << "\t" << patient->name;
        if (patient->name.length() < 8) {
            cout << "\t";
        }
        cout << "\t" << patient->age << "\t" << patient->diagnosis;
        if (patient->diagnosis.length() < 8) {
            cout << "\t";
        }
        cout << "\t" << patient->doctor
             << "\t\t" << (patient->admitted ? "Admitted" : "Discharged")
             << "\n";
    }

    void registerPatient() {
        cout << "\n--- Patient Registration ---\n";
        int id = readInteger("Enter patient ID: ", 1, numeric_limits<int>::max());
        if (inputClosed) {
            return;
        }
        if (findById(id) != NULL) {
            cout << "A patient with that ID already exists.\n";
            return;
        }

        Patient patient;
        patient.id = id;
        patient.name = readRequiredLine("Enter patient name: ");
        patient.age = readInteger("Enter age (0-130): ", 0, 130);
        patient.gender = readRequiredLine("Enter gender: ");
        patient.phone = readRequiredLine("Enter phone number: ");
        patient.diagnosis = readRequiredLine("Enter diagnosis: ");
        patient.doctor = readRequiredLine("Enter attending doctor: ");
        int status = readInteger("Enter status (1 = admitted, 2 = discharged): ", 1, 2);

        if (inputClosed) {
            return;
        }

        patient.admitted = status == 1;
        patients.push_back(patient);
        cout << "Patient registered successfully.\n";
    }

    void updateOrDischargePatient() {
        cout << "\n--- Update / Discharge ---\n";
        int id = readInteger("Enter patient ID: ", 1, numeric_limits<int>::max());
        if (inputClosed) {
            return;
        }

        Patient* patient = findById(id);
        if (patient == NULL) {
            cout << "Patient not found.\n";
            return;
        }

        printPatient(patient);
        cout << "1. Update patient details\n"
             << "2. Discharge patient\n"
             << "0. Back\n";
        int choice = readInteger("Choose an option: ", 0, 2);
        if (inputClosed || choice == 0) {
            return;
        }

        if (choice == 2) {
            if (!patient->admitted) {
                cout << "This patient has already been discharged.\n";
            } else {
                patient->admitted = false;
                cout << "Patient discharged successfully. The record is retained.\n";
            }
            return;
        }

        cout << "\n1. Name\n2. Age\n3. Gender\n4. Phone\n"
             << "5. Diagnosis\n6. Attending doctor\n";
        int field = readInteger("Choose a field to update: ", 1, 6);
        if (inputClosed) {
            return;
        }

        if (field == 1) {
            patient->name = readRequiredLine("Enter new name: ");
        } else if (field == 2) {
            patient->age = readInteger("Enter new age (0-130): ", 0, 130);
        } else if (field == 3) {
            patient->gender = readRequiredLine("Enter new gender: ");
        } else if (field == 4) {
            patient->phone = readRequiredLine("Enter new phone number: ");
        } else if (field == 5) {
            patient->diagnosis = readRequiredLine("Enter new diagnosis: ");
        } else {
            patient->doctor = readRequiredLine("Enter new attending doctor: ");
        }

        if (!inputClosed) {
            cout << "Patient record updated successfully.\n";
        }
    }

    void searchPatients() {
        cout << "\n--- Search Patients ---\n"
             << "1. Search by patient ID\n"
             << "2. Search by exact name (case-insensitive)\n";
        int choice = readInteger("Choose a search method: ", 1, 2);
        if (inputClosed) {
            return;
        }

        Patient* patient = NULL;
        if (choice == 1) {
            int id = readInteger("Enter patient ID: ", 1, numeric_limits<int>::max());
            if (inputClosed) {
                return;
            }
            patient = findById(id);
        } else {
            string name = readRequiredLine("Enter patient name: ");
            if (inputClosed) {
                return;
            }
            patient = findByName(name);
        }

        if (patient == NULL) {
            cout << "No matching patient found.\n";
        } else {
            printPatient(patient);
        }
    }

    void showSortedReport() {
        cout << "\n--- Sorting and Reports ---\n"
             << "1. Sort by patient ID\n"
             << "2. Sort by patient name\n"
             << "3. Sort by age\n";
        int sortBy = readInteger("Choose a sort order: ", 1, 3);
        if (inputClosed) {
            return;
        }

        sort(patients.begin(), patients.end(),
             [this, sortBy](const Patient& first, const Patient& second) {
                 if (sortBy == 1) {
                     return first.id < second.id;
                 }
                 if (sortBy == 2) {
                     string firstName = toLower(first.name);
                     string secondName = toLower(second.name);
                     return firstName == secondName
                         ? first.id < second.id
                         : firstName < secondName;
                 }
                 return first.age == second.age
                     ? first.id < second.id
                     : first.age < second.age;
             });

        int admittedCount = 0;
        int dischargedCount = 0;
        for (size_t i = 0; i < patients.size(); ++i) {
            if (patients[i].admitted) {
                ++admittedCount;
            } else {
                ++dischargedCount;
            }
        }

        cout << "\nPatient Report\n"
             << "Total patients: " << admittedCount + dischargedCount
             << " | Admitted: " << admittedCount
             << " | Discharged: " << dischargedCount << "\n";
        if (patients.empty()) {
            cout << "No patient records available.\n";
            return;
        }

        printTableHeader();
        for (size_t i = 0; i < patients.size(); ++i) {
            printPatientRow(&patients[i]);
        }
    }

public:
    HospitalManagementSystem() : inputClosed(false) {}

    void run() {
        while (!inputClosed) {
            cout << "\n========== HOSPITAL MANAGEMENT SYSTEM ==========\n"
                 << "1. Patient registration\n"
                 << "2. Update / discharge patient\n"
                 << "3. Search patient\n"
                 << "4. Sorting and report\n"
                 << "0. Exit\n";
            int choice = readInteger("Choose a module: ", 0, 4);
            if (inputClosed || choice == 0) {
                break;
            }

            if (choice == 1) {
                registerPatient();
            } else if (choice == 2) {
                updateOrDischargePatient();
            } else if (choice == 3) {
                searchPatients();
            } else {
                showSortedReport();
            }
        }
        cout << "\nHospital Management System closed.\n";
    }
};

int main() {
    HospitalManagementSystem system;
    system.run();
    return 0;
}