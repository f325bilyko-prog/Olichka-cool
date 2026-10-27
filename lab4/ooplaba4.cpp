#include <iostream>
#include <fstream>
#include <string>
using namespace std;

ofstream fout;

class Vehicle {
protected:
    string brand;
    int speed;
    int year;
public:
    Vehicle(string b, int s, int y) {
        brand = b;
        speed = s;
        year = y;
        fout << "Constructor of Vehicle works (" << brand << ")" << endl;
    }

    ~Vehicle() {
        fout << "Destructor of Vehicle works (" << brand << ")" << endl;
    }

    string getBrand() {
        return brand;
    }

    int getSpeed() {
        return speed;
    }

    void setSpeed(int s) {
        speed = s;
    }

    void print(ostream& out) {
        out << "Brand: " << brand << endl;
        out << "Max speed: " << speed << " km/h" << endl;
        out << "Year: " << year << endl;
    }
};

class Car : public Vehicle {
protected:
    int doors;
public:
    Car(string b, int s, int y, int d) : Vehicle(b, s, y) {
        doors = d;
        fout << "Constructor of Car works (" << brand << ")" << endl;
    }

    ~Car() {
        fout << "Destructor of Car works (" << brand << ")" << endl;
    }

    void print(ostream& out) {
        out << "Type: Car" << endl;
        Vehicle::print(out);
        out << "Doors: " << doors << endl;
    }
};

class Truck : public Car {
protected:
    int load;
public:
    Truck(string b, int s, int y, int d, int l) : Car(b, s, y, d) {
        load = l;
        fout << "Constructor of Truck works (" << brand << ")" << endl;
    }

    ~Truck() {
        fout << "Destructor of Truck works (" << brand << ")" << endl;
    }

    void print(ostream& out) {
        out << "Type: Truck" << endl;
        Vehicle::print(out);
        out << "Doors: " << doors << endl;
        out << "Load: " << load << " kg" << endl;
    }
};

class Steamship : public Vehicle {
protected:
    int passengers;
public:
    Steamship(string b, int s, int y, int p) : Vehicle(b, s, y) {
        passengers = p;
        fout << "Constructor of Steamship works (" << brand << ")" << endl;
    }

    ~Steamship() {
        fout << "Destructor of Steamship works (" << brand << ")" << endl;
    }

    void print(ostream& out) {
        out << "Type: Steamship" << endl;
        Vehicle::print(out);
        out << "Passengers: " << passengers << endl;
    }
};

class Plane : public Vehicle {
protected:
    int height;
public:
    Plane(string b, int s, int y, int h) : Vehicle(b, s, y) {
        height = h;
        fout << "Constructor of Plane works (" << brand << ")" << endl;
    }

    ~Plane() {
        fout << "Destructor of Plane works (" << brand << ")" << endl;
    }

    void print(ostream& out) {
        out << "Type: Plane" << endl;
        Vehicle::print(out);
        out << "Max height: " << height << " m" << endl;
    }
};

int main() {
    fout.open("vehicles.txt", ios::out | ios::trunc);

    if (!fout.is_open()) {
        cout << "Error: file did not open!" << endl;
        return 1;
    }

    {
        fout << "===== Creating objects =====" << endl;

        Car car("Toyota", 180, 2018, 4);
        Truck truck("MAN", 110, 2015, 2, 8000);
        Steamship ship("Titan", 40, 1999, 500);
        Plane plane("Boeing", 900, 2020, 12000);

        fout << endl << "===== Inherited methods =====" << endl;
        fout << "Car brand: " << car.getBrand() << endl;
        fout << "Car speed before: " << car.getSpeed() << " km/h" << endl;
        car.setSpeed(200);
        fout << "Car speed after: " << car.getSpeed() << " km/h" << endl;

        fout << endl << "===== Info about classes =====" << endl;
        car.print(fout);
        fout << endl;
        truck.print(fout);
        fout << endl;
        ship.print(fout);
        fout << endl;
        plane.print(fout);

        cout << "===== Info about classes =====" << endl;
        car.print(cout);
        cout << endl;
        truck.print(cout);
        cout << endl;
        ship.print(cout);
        cout << endl;
        plane.print(cout);

        fout << endl << "===== Deleting objects =====" << endl;
    }

    fout.close();

    ifstream fin("vehicles.txt");
    string line;
    cout << endl << "===== File vehicles.txt =====" << endl;
    while (getline(fin, line)) {
        cout << line << endl;
    }
    fin.close();

    return 0;
}