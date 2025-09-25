#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

// ------------------- Vehicle -------------------
class Vehicle {
protected:
        int ID;
        string name;
        double weight;

public:
    Vehicle(int id = 0, string n = "", double w = 0) {
        if (id < 0) throw invalid_argument("ID cannot be negative");
        if (w < 0) throw invalid_argument("Weight cannot be negative");
        if (n.empty()) throw invalid_argument("Name cannot be empty");
        ID = id;
        name = n;
        weight = w;
    }

    // Accessors
    int getID() const { return ID; }
    string getName() const { return name; }
    double getWeight() const { return weight; }

    // Mutators
    void setID(int id) {
        if (id < 0) throw invalid_argument("ID cannot be negative");
        ID = id;
    }
    void setName(const string& n) {
        if (n.empty()) throw invalid_argument("Name cannot be empty");
        name = n;
    }
    void setWeight(double w) {
        if (w < 0) throw invalid_argument("Weight cannot be negative");
        weight = w;
    }

    // Operator == (so sánh theo weight)
    bool operator==(const Vehicle& other) const {
        return this->weight == other.weight;
    }

    virtual void display() const {
        cout << "Vehicle[ID=" << ID << ", Name=" << name 
            << ", Weight=" << weight << "]" << endl;
    }

    virtual ~Vehicle() {}
};

// ------------------- Car -------------------
class Car : public Vehicle {
private:
    int nbSeats;

public:
    Car(int id = 0, string n = "", double w = 0, int seats = 0)
        : Vehicle(id, n, w) 
    {
        if (seats < 0) throw invalid_argument("Seats cannot be negative");
        nbSeats = seats;
    }

    int getSeats() const { return nbSeats; }
    void setSeats(int s) {
        if (s < 0) throw invalid_argument("Seats cannot be negative");
        nbSeats = s;
    }

    void display() const override {
        cout << "Car[ID=" << ID << ", Name=" << name 
            << ", Weight=" << weight
            << ", Seats=" << nbSeats << "]" << endl;
    }
};

// ------------------- Linked List -------------------
struct Node {
    Vehicle* data;
    Node* next;

    Node(Vehicle* v) : data(v), next(nullptr) {}
};

class VehicleList {
private:
    Node* head;

public:
    VehicleList() : head(nullptr) {}

    void add(Vehicle* v) {
        Node* newNode = new Node(v);
        if (!head) {
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next){ temp = temp->next;}
            temp->next = newNode;
        }
    }

    void display() const {
        Node* temp = head;
        while (temp) {
            temp->data->display();
            temp = temp->next;
        }
    }

    ~VehicleList() {
        Node* temp;
        while (head) {
            temp = head;
            head = head->next;
            delete temp->data;  // Giải phóng Vehicle
            delete temp;
        }
    }
};

// ------------------- Main -------------------
int main() {
    try {
        VehicleList list;

        // Thêm 2 Vehicle
        list.add(new Vehicle(1, "Bike", 100));
        list.add(new Vehicle(2, "Truck", 5000));

        // Thêm 8 Car
        list.add(new Car(3, "Sedan", 1500, 4));
        list.add(new Car(4, "SUV", 2000, 7));
        list.add(new Car(5, "Coupe", 1400, 2));
        list.add(new Car(6, "Van", 2500, 8));
        list.add(new Car(7, "Pickup", 2200, 5));
        list.add(new Car(8, "Bus", 8000, 40));
        list.add(new Car(9, "MiniBus", 3000, 15));
        list.add(new Car(10, "Cabriolet", 1600, 2));

        cout << "=== Vehicle List ===" << endl;
        list.display();

        // Test operator==
        Vehicle v1(11, "Test1", 500);
        Vehicle v2(12, "Test2", 500);
        cout << "v1 == v2 ? " << (v1 == v2 ? "True" : "False") << endl;

    } catch (const exception& e) {
        cerr << "Exception: " << e.what() << endl;
    }

    return 0;
}
