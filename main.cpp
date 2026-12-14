
#include <iostream>
#include <fstream>
#include <string>
#include <memory>
#include <unordered_map>
#include <stdexcept>
#include <iomanip>
#include <limits>
#include <ctime>
#include <sstream>

using namespace std;

// ================= BASE CLASS =================

class Violation {
protected:
    string vehicleNumber;
    string ownerName;

public:
    Violation(string vehicle, string owner)
        : vehicleNumber(vehicle), ownerName(owner) {}

    virtual double fine() = 0;

    virtual string getType() const = 0;

    string getVehicleNumber() const {
        return vehicleNumber;
    }

    string getOwnerName() const {
        return ownerName;
    }

    virtual ~Violation() {}
};

// ================= SIGNAL JUMP =================

class SignalJump : public Violation {
private:
    static unordered_map<string, int> counter;

public:
    SignalJump(string vehicle, string owner)
        : Violation(vehicle, owner) {}

    double fine() override {
        int count = ++counter[vehicleNumber];

        double amount = 1000;

        if (count > 1)
            amount *= 2;

        return amount;
    }

    string getType() const override {
        return "Signal Jumping";
    }

    static void restore(string vehicle) {
        ++counter[vehicle];
    }
};

unordered_map<string, int> SignalJump::counter;


// ================= OVER SPEED =================

class OverSpeed : public Violation {
private:
    static unordered_map<string, int> counter;

public:
    OverSpeed(string vehicle, string owner)
        : Violation(vehicle, owner) {}

    double fine() override {
        int count = ++counter[vehicleNumber];

        double amount = 2000;

        if (count > 1)
            amount *= 2;

        return amount;
    }

    string getType() const override {
        return "Over Speeding";
    }

    static void restore(string vehicle) {
        ++counter[vehicle];
    }
};

unordered_map<string, int> OverSpeed::counter;


// ================= NO HELMET =================

class NoHelmet : public Violation {
private:
    static unordered_map<string, int> counter;

public:
    NoHelmet(string vehicle, string owner)
        : Violation(vehicle, owner) {}

    double fine() override {
        int count = ++counter[vehicleNumber];

        double amount = 500;

        if (count > 1)
            amount *= 2;

        return amount;
    }

    string getType() const override {
        return "No Helmet";
    }

    static void restore(string vehicle) {
        ++counter[vehicle];
    }
};

unordered_map<string, int> NoHelmet::counter;


// ================= CHALLAN DESK =================

class ChallanDesk {
private:
    const string filename = "challans.txt";

    string getDateTime() {
        time_t now = time(nullptr);
        string result = ctime(&now);

        if (!result.empty() && result.back() == '\n')
            result.pop_back();

        return result;
    }

    void restoreCounters() {
        ifstream file(filename);

        if (!file.is_open())
            return;

        string line;

        while (getline(file, line)) {
            stringstream ss(line);

            string vehicle, owner, type, amount, date;

            if (!getline(ss, vehicle, '|') ||
                !getline(ss, owner, '|') ||
                !getline(ss, type, '|') ||
                !getline(ss, amount, '|') ||
                !getline(ss, date))
                continue;

            if (type == "Signal Jumping")
                SignalJump::restore(vehicle);

            else if (type == "Over Speeding")
                OverSpeed::restore(vehicle);

            else if (type == "No Helmet")
                NoHelmet::restore(vehicle);
        }

        file.close();
    }

public:
    ChallanDesk() {
        restoreCounters();
    }

    void generateChallan() {
        string vehicle, owner;
        int choice;

        cout << "\nEnter Vehicle Number: ";
        getline(cin, vehicle);

        if (vehicle.empty() || vehicle.find('|') != string::npos)
            throw invalid_argument("Invalid vehicle number!");

        cout << "Enter Owner Name: ";
        getline(cin, owner);

        if (owner.empty() || owner.find('|') != string::npos)
            throw invalid_argument("Invalid owner name!");

        cout << "\nSelect Violation Type:\n";
        cout << "1. Signal Jumping\n";
        cout << "2. Over Speeding\n";
        cout << "3. No Helmet\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            throw invalid_argument("Invalid menu input!");
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        unique_ptr<Violation> v;

        switch (choice) {
            case 1:
                v = make_unique<SignalJump>(vehicle, owner);
                break;

            case 2:
                v = make_unique<OverSpeed>(vehicle, owner);
                break;

            case 3:
                v = make_unique<NoHelmet>(vehicle, owner);
                break;

            default:
                throw invalid_argument("Invalid violation choice!");
        }

        // Runtime polymorphism
        double amount = v->fine();

        ofstream file(filename, ios::app);

        if (!file.is_open())
            throw runtime_error("Unable to open challans.txt!");

        file << v->getVehicleNumber() << "|"
             << v->getOwnerName() << "|"
             << v->getType() << "|"
             << amount << "|"
             << getDateTime() << "\n";

        if (!file)
            throw runtime_error("Error while writing challan!");

        file.close();

        cout << "\n========== CHALLAN GENERATED ==========\n";
        cout << "Vehicle Number : " << vehicle << "\n";
        cout << "Owner Name     : " << owner << "\n";
        cout << "Violation      : " << v->getType() << "\n";
        cout << "Fine Amount    : Rs. " << amount << "\n";
        cout << "Status         : Successfully Saved\n";
        cout << "=======================================\n";
    }

    void searchChallan() {
        string vehicle;
        bool found = false;

        cout << "\nEnter Vehicle Number to Search: ";
        getline(cin, vehicle);

        if (vehicle.empty() || vehicle.find('|') != string::npos)
            throw invalid_argument("Invalid vehicle number!");

        ifstream file(filename);

        if (!file.is_open())
            throw runtime_error("Unable to open challans.txt!");

        string line;

        cout << "\n========== SEARCH RESULTS ==========\n";

        while (getline(file, line)) {
            stringstream ss(line);

            string v, owner, type, amount, date;

            if (!getline(ss, v, '|') ||
                !getline(ss, owner, '|') ||
                !getline(ss, type, '|') ||
                !getline(ss, amount, '|') ||
                !getline(ss, date))
                continue;

            if (v == vehicle) {
                found = true;

                cout << "\nVehicle Number : " << v << "\n";
                cout << "Owner Name     : " << owner << "\n";
                cout << "Violation      : " << type << "\n";
                cout << "Fine Amount    : Rs. " << amount << "\n";
                cout << "Date & Time    : " << date << "\n";
                cout << "------------------------------------\n";
            }
        }

        file.close();

        if (!found)
            cout << "\nNo challan found for this vehicle!\n";

        cout << "====================================\n";
    }

    void displayAllChallans() {
        ifstream file(filename);

        if (!file.is_open())
            throw runtime_error("Unable to open challans.txt!");

        string line;

        cout << "\n========== ALL CHALLANS ==========\n";

        bool found = false;

        while (getline(file, line)) {
            cout << line << "\n";
            found = true;
        }

        if (!found)
            cout << "No records available.\n";

        file.close();
        cout << "==================================\n";
    }
};


// ================= MAIN FUNCTION =================

int main() {
    ChallanDesk desk;
    int choice;

    while (true) {
        try {
            cout << "\n";
            cout << "====================================\n";
            cout << "  TRAFFIC VIOLATION & CHALLAN SYSTEM\n";
            cout << "====================================\n";
            cout << "1. Generate New Challan\n";
            cout << "2. Search Challan by Vehicle Number\n";
            cout << "3. Display All Challans\n";
            cout << "4. Exit\n";
            cout << "====================================\n";
            cout << "Enter Your Choice: ";

            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                throw invalid_argument("Please enter a valid number!");
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice) {
                case 1:
                    desk.generateChallan();
                    break;

                case 2:
                    desk.searchChallan();
                    break;

                case 3:
                    desk.displayAllChallans();
                    break;

                case 4:
                    cout << "\nThank you for using the system!\n";
                    return 0;

                default:
                    throw invalid_argument("Invalid menu choice!");
            }
        }
        catch (const invalid_argument& e) {
            cout << "\nInput Error: " << e.what() << "\n";
        }
        catch (const exception& e) {
            cout << "\nSystem Error: " << e.what() << "\n";
        }
    }

    return 0;
}
