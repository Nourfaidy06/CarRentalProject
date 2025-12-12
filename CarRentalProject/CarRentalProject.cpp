#include <iostream>
#include <string>
#include <vector>
#include <fstream>
using namespace std;

struct Car {
    string brand;
    string name;
    string model;
    string color;
    string plate_num;
    double rentperday;
    bool availability;
    int id;

};
struct customer {
    string name;
    int phone_num;
    int rentedcarid;
    
};

void displaycar(Car car) {
    cout << "Car details:\n";
    cout << "brand of the car: " << car.brand << endl;
    cout << "Name of the car: " << car.name << endl;
    cout << "Year model: " << car.model<<"\t";
    cout << "Car plate number: " << car.plate_num << "\t";
    cout << "Color: " << car.color << "\t";
    cout << "ID: " << car.id << "\t";
    cout << "Renting price per day: " << car.rentperday<<endl;

}
int findCarById(Car cars[], int totalCars, int id) {
    for (int i = 0; i < totalCars; ++i) {
        if (cars[i].id == id) {
            return i; // found, return index
        }
    }
    return -1; // not found
}

int main() {
    Car cars[12] = {
    {"Hyundai", "Elantra", "2022", "Red", "ABK 315", 500, 1, 1},
    {"Toyota", "Corolla", "2021", "White", "XYZ 101", 450, 1, 2},
    {"Honda", "Civic", "2020", "Black", "DEF 202", 480, 1, 3},
    {"Ford", "Focus", "2019", "Blue", "GHI 303", 430, 1, 4},
    {"Mazda", "3", "2021", "Silver", "JKL 404", 460, 1, 5},
    {"Nissan", "Sentra", "2020", "Gray", "MNO 505", 440, 1, 6},
    {"Kia", "Forte", "2022", "Red", "PQR 606", 455, 1, 7},
    {"Chevrolet", "Cruze", "2019", "Blue", "STU 707", 420, 1, 8},
    {"Volkswagen", "Jetta", "2021", "White", "VWX 808", 470, 1, 9},
    {"Subaru", "Impreza", "2020", "Silver", "YZA 909", 475, 1, 10},
    {"BMW", "320i", "2022", "Black", "BWM 010", 700, 1, 11},
    {"Mercedes", "C200", "2022", "White", "MRD 020", 750, 1, 12}
    };


    vector<customer> customers;


    cout << "\t\t\tWelcome to Joey's Rental Service\t\t\t" << endl;
    cout << "Listed Cars:\n";
    for (int i = 0; i < 12; ++i)
        displaycar(cars[i]);

    double totalcost = 0;
    int carId;
    int carIndex;
    int n = 1;
    for (int i = 0; i < n; i++) {
        customer c; 

        cout << "\n\nPlease enter your full name:\n";
        cin.ignore(); 
        getline(cin, c.name);

        cout << "\nPlease enter your phone number:\n";
        cin >> c.phone_num;

        int carId;
        int carIndex;

        do {
            cout << "\nPlease enter the ID for the car you'd like to rent:\n";
            cin >> carId;
            carIndex = findCarById(cars, 12, carId);

            if (carIndex == -1) {
                cout << "Car not found, please try again.\n";
            }
            else if (cars[carIndex].availability == 0) {
                cout << "Sorry, this car is already rented. Choose another one.\n";
                carIndex = -1;
            }

        } while (carIndex == -1);

        c.rentedcarid = carId;
        cars[carIndex].availability = 0;

        customers.push_back(c); 

        cout << "The car is now rented! Proceed to pick up\n";
        cout << "Process another rental? (Y/N): ";
        char response;
        cin >> response;

        if (response == 'Y' || response == 'y') {
            n++; 
        }
        else {
            break; 
        }
    }





        return 0;
}
