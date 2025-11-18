#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

string companyName = "Footsubishi Ltd";
class Vehicle {
protected:
    string brand;
    string model;

public:
    static int count; 

    Vehicle(string b, string m) : brand(b), model(m) {
        count++;
    }

    virtual void displayInfo() const {
        cout << "Brand: " << brand << ", Model: " << model << endl;
    }
    void updateModel() {
        string newModel;
        cout << "Enter new model for " << brand << ": ";
        cin >> newModel; 
        model = newModel;
    }

    virtual string getInfo() const {
        return "Brand: " + brand + ", Model: " + model;
    }

    virtual ~Vehicle() {}
};

int Vehicle::count = 0; 

class Car : public Vehicle {
    int seats;

public:
    Car(string b, string m, int s) : Vehicle(b, m) {
        if (s < 0) throw invalid_argument("Invalid number of seats!");
        seats = s;
    }

    void displayInfo() const override {
        cout << "[Car] Brand: " << brand << ", Model: " << model
             << ", Seats: " << seats << endl;
    }

    string getInfo() const override {
        return "[Car] " + brand + " " + model + " Seats: " + to_string(seats);
    }
};
class Motorbike : public Vehicle {
    int engineCapacity;

public:
    Motorbike(string b, string m, int e) : Vehicle(b, m) {
        if (e < 0) throw invalid_argument("Invalid engine capacity!");
        engineCapacity = e;
    }

    void displayInfo() const override {
        cout << "[Motorbike] Brand: " << brand << ", Model: " << model
             << ", Engine Capacity: " << engineCapacity << "cc" << endl;
    }

    string getInfo() const override {
        return "[Motorbike] " + brand + " " + model + 
               " Engine: " + to_string(engineCapacity) + "cc";
    }
};
int main() {
    cout << "Company: " << companyName << endl;

    vector<Vehicle*> vehicles;

    try {
        vehicles.push_back(new Car("Subaru", "Outback", 65));
        vehicles.push_back(new Car("Mercedes-Benz", "S-Class", 14));
        vehicles.push_back(new Motorbike("Bajaj", "BM150", 25));
        vehicles.push_back(new Motorbike("Kawasaki", "Ninja", 404));

    } catch (const invalid_argument& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    cout << "\nTotal Vehicles Created: " << Vehicle::count << endl << endl;
    for (auto v : vehicles) {
        v->displayInfo();
    }
    ofstream outFile("vehicles.txt");
    if (outFile.is_open()) {
        for (auto v : vehicles) {
            outFile << v->getInfo() << endl;
        }
        outFile.close();
        cout << "\n✅ Vehicle details written to vehicles.txt" << endl;
    }
    cout << "\n📂 Reading data from file:\n";
    ifstream inFile("vehicles.txt");
    string line;
    while (getline(inFile, line)) {
        cout << line << endl;
    }
    for (auto v : vehicles) {
        delete v;
    }

    return 0;
}
