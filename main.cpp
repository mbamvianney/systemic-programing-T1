#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <cstring>

using namespace std;

class Truck {
private:
    char* manufacturer;
    char* model;
    double engine_volume;
    double weight;
    char* fuel;
    bool trailer;
    double weight_with_trailer;

public:
    // Default constructor
    Truck(const char* m = "", const char* mod = "", double eng = 0,
          double w = 0, const char* f = "", bool t = false, double wt = 0)
    {
        manufacturer = new char[strlen(m) + 1];
        strcpy(manufacturer, m);

        model = new char[strlen(mod) + 1];
        strcpy(model, mod);

        fuel = new char[strlen(f) + 1];
        strcpy(fuel, f);

        engine_volume = eng;
        weight = w;
        trailer = t;
        weight_with_trailer = wt;
    }

    // Destructor
    ~Truck() {
        delete[] manufacturer;
        delete[] model;
        delete[] fuel;
    }

    // Copy constructor
    Truck(const Truck& other) {
        manufacturer = new char[strlen(other.manufacturer) + 1];
        strcpy(manufacturer, other.manufacturer);

        model = new char[strlen(other.model) + 1];
        strcpy(model, other.model);

        fuel = new char[strlen(other.fuel) + 1];
        strcpy(fuel, other.fuel);

        engine_volume = other.engine_volume;
        weight = other.weight;
        trailer = other.trailer;
        weight_with_trailer = other.weight_with_trailer;
    }

    // Copy assignment
    Truck& operator=(const Truck& other) {
        if (this != &other) {
            delete[] manufacturer;
            delete[] model;
            delete[] fuel;

            manufacturer = new char[strlen(other.manufacturer) + 1];
            strcpy(manufacturer, other.manufacturer);

            model = new char[strlen(other.model) + 1];
            strcpy(model, other.model);

            fuel = new char[strlen(other.fuel) + 1];
            strcpy(fuel, other.fuel);

            engine_volume = other.engine_volume;
            weight = other.weight;
            trailer = other.trailer;
            weight_with_trailer = other.weight_with_trailer;
        }
        return *this;
    }

    // Move constructor
    Truck(Truck&& other) noexcept {
        manufacturer = other.manufacturer;
        model = other.model;
        fuel = other.fuel;

        engine_volume = other.engine_volume;
        weight = other.weight;
        trailer = other.trailer;
        weight_with_trailer = other.weight_with_trailer;

        other.manufacturer = nullptr;
        other.model = nullptr;
        other.fuel = nullptr;
    }

    // Move assignment
    Truck& operator=(Truck&& other) noexcept {
        if (this != &other) {
            delete[] manufacturer;
            delete[] model;
            delete[] fuel;

            manufacturer = other.manufacturer;
            model = other.model;
            fuel = other.fuel;

            engine_volume = other.engine_volume;
            weight = other.weight;
            trailer = other.trailer;
            weight_with_trailer = other.weight_with_trailer;

            other.manufacturer = nullptr;
            other.model = nullptr;
            other.fuel = nullptr;
        }
        return *this;
    }

    // Getter
    double getWeight() const {
        return weight;
    }

    // Input
    void input() {
        char temp[100];

        cout << "Manufacturer: ";
        cin >> temp;
        delete[] manufacturer;
        manufacturer = new char[strlen(temp) + 1];
        strcpy(manufacturer, temp);

        cout << "Model: ";
        cin >> temp;
        delete[] model;
        model = new char[strlen(temp) + 1];
        strcpy(model, temp);

        cout << "Engine volume: ";
        cin >> engine_volume;

        cout << "Weight: ";
        cin >> weight;

        cout << "Fuel: ";
        cin >> temp;
        delete[] fuel;
        fuel = new char[strlen(temp) + 1];
        strcpy(fuel, temp);

        cout << "Trailer (1/0): ";
        cin >> trailer;

        cout << "Weight with trailer: ";
        cin >> weight_with_trailer;
    }

    // Output
    void print() const {
        cout << left << setw(12) << manufacturer
             << setw(10) << model
             << setw(10) << engine_volume
             << setw(10) << weight
             << setw(10) << fuel
             << setw(10) << (trailer ? "Yes" : "No")
             << setw(15) << weight_with_trailer << endl;
    }
};

int main() {
    vector<Truck> trucks;

    // input 5 trucks
    for (int i = 0; i < 5; i++) {
        cout << "\nTruck " << i + 1 << endl;
        Truck t;
        t.input();
        trucks.push_back(t);
    }

    // sort by weight descending
    sort(trucks.begin(), trucks.end(), [](Truck a, Truck b) {
        return a.getWeight() > b.getWeight();
    });

    // print
    cout << "\nSorted Trucks:\n";
    cout << "----------------------------------------------------------\n";

    for (int i = 0; i < trucks.size(); i++) {
        trucks[i].print();
    }

    // clear vector
    trucks.clear();

    cout << "\nVector cleared\n";

    return 0;
}