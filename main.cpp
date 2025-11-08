#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

// ------------------ PERSON BASE CLASS ------------------
class Person {
protected:
    string name;
    int age;
public:
    Person(string n = "Unknown", int a = 0) : name(n), age(a) {}
    virtual void display() {
        cout << "Name: " << name << ", Age: " << age << endl;
    }
    virtual string toString() const {
        return name + "," + to_string(age);
    }
    virtual ~Person() {}
};

// ------------------ TENANT CLASS ------------------
class Tenant : public Person {
    int roomNumber;
    vector<string> familyMembers; // New addition
public:
    Tenant(string n = "Unknown", int a = 0, int r = 0, vector<string> fam = {})
        : Person(n, a), roomNumber(r), familyMembers(fam) {}

    void display() override {
        cout << "Tenant -> ";
        Person::display();
        cout << "Room Number: " << roomNumber << endl;
        cout << "Family Members (" << familyMembers.size() << "): ";
        if (familyMembers.empty()) cout << "None";
        else {
            for (auto &m : familyMembers) cout << m << " ";
        }
        cout << endl;
    }

    string toString() const override {
        string data = "Tenant," + Person::toString() + "," + to_string(roomNumber);
        data += ",Family:";
        for (size_t i = 0; i < familyMembers.size(); ++i) {
            data += familyMembers[i];
            if (i != familyMembers.size() - 1)
                data += "|";  // separate names with |
        }
        return data;
    }
};

// ------------------ WORKER CLASS ------------------
class Worker : public Person {
    string workType;
    double salary;
public:
    Worker(string n = "Unknown", int a = 0, string wt = "General", double s = 0)
        : Person(n, a), workType(wt), salary(s) {}

    void display() override {
        cout << "Worker -> ";
        Person::display();
        cout << "Work Type: " << workType << ", Salary: " << salary << endl;
    }

    string toString() const override {
        return "Worker," + Person::toString() + "," + workType + "," + to_string(salary);
    }
};

// ------------------ WATCHMAN CLASS ------------------
class Watchman : public Worker {
public:
    Watchman(string n = "Unknown", int a = 0, double s = 0)
        : Worker(n, a, "Watchman", s) {}
    void display() override {
        cout << "Watchman -> ";
        Person::display();
        cout << "Salary: " << getSalary() << endl;
    }

    double getSalary() const {
        stringstream ss(toString());
        string temp;
        vector<string> parts;
        while (getline(ss, temp, ',')) parts.push_back(temp);
        if (parts.size() >= 4)
            return stod(parts[3]);
        return 0;
    }

    string toString() const override {
        return "Watchman," + Person::toString() + "," + to_string(getSalary());
    }
};

// ------------------ SECRETARY CLASS ------------------
class Secretary : public Person {
    double salary;
public:
    Secretary(string n = "Unknown", int a = 0, double s = 0) : Person(n, a), salary(s) {}
    void display() override {
        cout << "Secretary -> ";
        Person::display();
        cout << "Salary: " << salary << endl;
    }
    string toString() const override {
        return "Secretary," + Person::toString() + "," + to_string(salary);
    }
};

// ------------------ BUILDING CLASS ------------------
class Building {
    string buildingName;
    vector<Tenant> tenants;
    vector<Worker> workers;
    Watchman* watchman;
    Secretary* secretary;
    static const int totalRooms = 500;

public:
    Building(string name) : buildingName(name), watchman(nullptr), secretary(nullptr) {}

    void addTenant(const Tenant& t) {
        if (tenants.size() < totalRooms)
            tenants.push_back(t);
        else
            cout << "No more rooms available!\n";
    }

    void addWorker(const Worker& w) {
        workers.push_back(w);
    }

    void setWatchman(Watchman* w) { watchman = w; }
    void setSecretary(Secretary* s) { secretary = s; }

    void displayDetails() {
        cout << "\n--- Building: " << buildingName << " ---\n";
        cout << "Total Rooms: " << totalRooms << "\n";

        cout << "\n--- Secretary ---\n";
        if (secretary) secretary->display();
        else cout << "No Secretary assigned.\n";

        cout << "\n--- Watchman ---\n";
        if (watchman) watchman->display();
        else cout << "No Watchman assigned.\n";

        cout << "\n--- Tenants ---\n";
        for (auto &t : tenants) t.display();

        cout << "\n--- Workers ---\n";
        for (auto &w : workers) w.display();
    }

    // ---------- FILE HANDLING ----------
    void saveToFile(const string& filename) {
        ofstream file(filename);
        if (!file) {
            cout << "Error opening file for writing!\n";
            return;
        }

        file << "Building:" << buildingName << "\n";
        if (secretary) file << secretary->toString() << "\n";
        if (watchman) file << watchman->toString() << "\n";
        for (auto &t : tenants) file << t.toString() << "\n";
        for (auto &w : workers) file << w.toString() << "\n";

        file.close();
        cout << "\nData saved successfully to " << filename << "!\n";
    }

    ~Building() {
        delete watchman;
        delete secretary;
    }
};

// ------------------ MAIN FUNCTION ------------------
int main() {
    Building b("Sunrise Residency");
    int choice;

    do {
        cout << "\n===== BUILDING MANAGEMENT MENU =====\n";
        cout << "1. Add Tenant (with Family)\n";
        cout << "2. Add Worker (with Salary)\n";
        cout << "3. Add Watchman\n";
        cout << "4. Add Secretary (with Salary)\n";
        cout << "5. Display All Details\n";
        cout << "6. Save to File\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string name; int age, room, count;
            cout << "Enter Tenant Name: "; cin >> name;
            cout << "Enter Age: "; cin >> age;
            cout << "Enter Room Number: "; cin >> room;
            cout << "How many family members with tenant? ";
            cin >> count;

            vector<string> family;
            for (int i = 0; i < count; ++i) {
                string member;
                cout << "Enter member " << i + 1 << " name: ";
                cin >> member;
                family.push_back(member);
            }

            b.addTenant(Tenant(name, age, room, family));
        }
        else if (choice == 2) {
            string name, work; int age; double salary;
            cout << "Enter Worker Name: "; cin >> name;
            cout << "Enter Age: "; cin >> age;
            cout << "Enter Work Type: "; cin >> work;
            cout << "Enter Salary: "; cin >> salary;
            b.addWorker(Worker(name, age, work, salary));
        }
        else if (choice == 3) {
            string name; int age; double salary;
            cout << "Enter Watchman Name: "; cin >> name;
            cout << "Enter Age: "; cin >> age;
            cout << "Enter Salary: "; cin >> salary;
            b.setWatchman(new Watchman(name, age, salary));
        }
        else if (choice == 4) {
            string name; int age; double salary;
            cout << "Enter Secretary Name: "; cin >> name;
            cout << "Enter Age: "; cin >> age;
            cout << "Enter Salary: "; cin >> salary;
            b.setSecretary(new Secretary(name, age, salary));
        }
        else if (choice == 5) {
            b.displayDetails();
        }
        else if (choice == 6) {
            b.saveToFile("building_data.txt");
        }

    } while (choice != 0);

    cout << "Exiting program...\n";
    return 0;
}
