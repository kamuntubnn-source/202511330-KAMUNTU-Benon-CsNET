
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <regex>

using namespace std;


class User {
private:
    string name;
    string email;
    string phone;

public:
    User() {}

    User(string name, string email, string phone) {
        this->name = name;
        this->email = email;
        this->phone = phone;
    }

    string getName() const {
        return name;
    }

    string getEmail() const {
        return email;
    }

    string getPhone() const {
        return phone;
    }

    void setName(string name) {
        this->name = name;
    }

    void setEmail(string email) {
        this->email = email;
    }

    void setPhone(string phone) {
        this->phone = phone;
    }
};


class VehicleOwner : public User {
public:
    VehicleOwner() : User() {}

    VehicleOwner(string name, string email, string phone)
        : User(name, email, phone) {}
};


class Vehicle {
private:
    string plateNumber;
    string vehicleType;
    int year;
    VehicleOwner owner;

public:
    Vehicle() {}

    Vehicle(string plateNumber, string vehicleType,
            int year, VehicleOwner owner) {
        this->plateNumber = plateNumber;
        this->vehicleType = vehicleType;
        this->year = year;
        this->owner = owner;
    }

    string getPlateNumber() const {
        return plateNumber;
    }

    string getVehicleType() const {
        return vehicleType;
    }

    int getYear() const {
        return year;
    }

    VehicleOwner getOwner() const {
        return owner;
    }
};


bool validateEmail(string email) {
    regex pattern("^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\\.[A-Za-z]{2,}$");
    return regex_match(email, pattern);
}

bool validatePhone(string phone) {

    if (phone.length() != 13)
        return false;

    if (phone.substr(0, 4) != "+250")
        return false;

    for (int i = 4; i < phone.length(); i++) {
        if (!isdigit(phone[i]))
            return false;
    }

    return true;
}

bool validatePlate(string plate) {
    regex pattern("^R[A-Z]{2}[0-9]{3}[A-Z]$");
    return regex_match(plate, pattern);
}


void addRecord() {

    string plate, type, name, email, phone;
    int year;

    do {
        cout << "Enter Plate Number (RAA123A): ";
        cin >> plate;

        if (!validatePlate(plate))
            cout << "Invalid Plate Number!\n";

    } while (!validatePlate(plate));

    cout << "Enter Vehicle Type: ";
    cin >> type;

    cout << "Enter Year: ";
    cin >> year;

    cin.ignore();

    cout << "Enter Owner Name: ";
    getline(cin, name);

    do {
        cout << "Enter Email: ";
        getline(cin, email);

        if (!validateEmail(email))
            cout << "Invalid Email!\n";

    } while (!validateEmail(email));

    do {
        cout << "Enter Phone (+2507XXXXXXXX): ";
        getline(cin, phone);

        if (!validatePhone(phone))
            cout << "Invalid Phone Number!\n";

    } while (!validatePhone(phone));

    VehicleOwner owner(name, email, phone);
    Vehicle vehicle(plate, type, year, owner);

    ofstream file("records.txt", ios::app);

    if (file.is_open()) {
        file << vehicle.getPlateNumber() << ","
             << vehicle.getVehicleType() << ","
             << vehicle.getYear() << ","
             << owner.getName() << ","
             << owner.getEmail() << ","
             << owner.getPhone()
             << endl;

        file.close();
        cout << "\nRecord Saved Successfully!\n";
    }
}

// ================= DISPLAY RECORDS =================

void displayRecords() {

    ifstream file("records.txt");

    if (!file) {
        cout << "No records found.\n";
        return;
    }

    string line;

    cout << left
         << setw(12) << "Plate"
         << setw(15) << "Type"
         << setw(8) << "Year"
         << setw(20) << "Owner"
         << setw(30) << "Email"
         << setw(15) << "Phone"
         << endl;

    cout << string(100, '-') << endl;

    while (getline(file, line)) {

        stringstream ss(line);

        string plate, type, yearStr,
               name, email, phone;

        getline(ss, plate, ',');
        getline(ss, type, ',');
        getline(ss, yearStr, ',');
        getline(ss, name, ',');
        getline(ss, email, ',');
        getline(ss, phone, ',');

        cout << left
             << setw(12) << plate
             << setw(15) << type
             << setw(8) << yearStr
             << setw(20) << name
             << setw(30) << email
             << setw(15) << phone
             << endl;
    }

    file.close();
}

// ================= SEARCH VEHICLE =================

void searchVehicle() {

    string searchPlate;
    cout << "Enter Plate Number: ";
    cin >> searchPlate;

    ifstream file("records.txt");

    string line;
    bool found = false;

    while (getline(file, line)) {

        stringstream ss(line);

        string plate, type, year,
               name, email, phone;

        getline(ss, plate, ',');
        getline(ss, type, ',');
        getline(ss, year, ',');
        getline(ss, name, ',');
        getline(ss, email, ',');
        getline(ss, phone, ',');

        if (plate == searchPlate) {

            cout << "\nVehicle Found\n";
            cout << "Plate Number : " << plate << endl;
            cout << "Vehicle Type : " << type << endl;
            cout << "Year         : " << year << endl;
            cout << "Owner Name   : " << name << endl;
            cout << "Email        : " << email << endl;
            cout << "Phone        : " << phone << endl;

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Vehicle does not exist in the system.\n";
    }

    file.close();
}

// ====================== MAIN ======================

int main() {

    int choice;

    do {

        cout << "\n===== VEHICLE REGISTRATION SYSTEM =====\n";
        cout << "1. Add Vehicle Record\n";
        cout << "2. Display All Records\n";
        cout << "3. Search Vehicle\n";
        cout << "4. Exit\n";
        cout << "Choose Option: ";
        cin >> choice;

        switch (choice) {

        case 1:
            addRecord();
            break;

        case 2:
            displayRecords();
            break;

        case 3:
            searchVehicle();
            break;

        case 4:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 4);

    return 0;
}
