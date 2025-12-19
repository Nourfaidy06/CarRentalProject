#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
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
    string first_name;
    string last_name;
    string phone_num;
    int rentedcarid;
};

void displaycar(const Car& car) {
    cout << "Car details:\n";
    cout << "brand of the car: " << car.brand << endl;
    cout << "Name of the car: " << car.name << endl;
    cout << "Year model: " << car.model << "\t";
    cout << "Car plate number: " << car.plate_num << "\t";
    cout << "Color: " << car.color << "\t";
    cout << "ID: " << car.id << "\t";
    cout << "Renting price per day: " << car.rentperday << endl;
}

int findCarById(const vector<Car>& cars, int id) {
    for (int i = 0; i < cars.size(); ++i) {
        if (cars[i].id == id) {
            return i;
        }
    }
    return -1;
}

void displayCustomer(const customer& c, const vector<Car>& cars) {
    cout << "Customer details:\n";
    cout << "Name: " << c.first_name << " " << c.last_name << endl;
    cout << "Phone: " << c.phone_num << endl;
    cout << "Rented Car ID: " << c.rentedcarid << endl;
    int carIndex = findCarById(cars, c.rentedcarid);
    if (carIndex != -1) {
        cout << "Rented Car: " << cars[carIndex].brand << " " << cars[carIndex].name << " (" << cars[carIndex].plate_num << ")\n";
    }
    else {
        cout << "Rented Car: Not found\n";
    }
}

void saveCarsToTextFile(const vector<Car>& cars, const string& filename) {
    ofstream file(filename);
    if (!file) {
        cout << "Error opening file for saving cars." << endl;
        return;
    }
    for (int i = 0; i < cars.size(); ++i) {
        file << cars[i].brand << " " << cars[i].name << " " << cars[i].model << " " << cars[i].color << " "
            << cars[i].plate_num << " " << cars[i].rentperday << " " << (cars[i].availability ? 1 : 0) << " " << cars[i].id << endl;
    }
    file.close();
}

bool loadCarsFromTextFile(vector<Car>& cars, const string& filename) {
    ifstream file(filename);
    if (!file) return false;
    cars.clear();
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Car car;
        if (ss >> car.brand >> car.name >> car.model >> car.color >> car.plate_num >> car.rentperday >> car.availability >> car.id) {
            cars.push_back(car);
        }
    }
    file.close();
    return true;
}

void saveCustomersToTextFile(const vector<customer>& customers, const string& filename) {
    ofstream file(filename);
    if (!file) {
        cout << "Error opening file for saving customers." << endl;
        return;
    }
    for (int i = 0; i < customers.size(); ++i) {
        file << customers[i].first_name << " " << customers[i].last_name << " " << customers[i].phone_num << " " << customers[i].rentedcarid << endl;
    }
    file.close();
}

bool loadCustomersFromTextFile(vector<customer>& customers, const string& filename) {
    ifstream file(filename);
    if (!file) return false;
    customers.clear();
    customer c;
    while (file >> c.first_name >> c.last_name >> c.phone_num >> c.rentedcarid) {
        customers.push_back(c);
    }
    file.close();
    return true;
}

int findCustomerByRentedCarId(const vector<customer>& customers, int carId) {
    for (int i = 0; i < customers.size(); ++i) {
        if (customers[i].rentedcarid == carId) {
            return i;
        }
    }
    return -1;
}

int main() {
    vector<Car> cars;
    vector<customer> customers;

    if (!loadCarsFromTextFile(cars, "cars_data.txt")) {
        cars = {
            {"Hyundai", "Elantra", "2022", "Red", "ABK315", 500, 1, 1},
            {"Toyota", "Corolla", "2021", "White", "XYZ101", 450, 1, 2},
            {"Honda", "Civic", "2020", "Black", "DEF202", 480, 1, 3},
            {"Ford", "Focus", "2019", "Blue", "GHI303", 430, 0, 4},
            {"Mazda", "3", "2021", "Silver", "JKL404", 460, 1, 5},
            {"Nissan", "Sentra", "2020", "Gray", "MNO505", 440, 1, 6},
            {"Kia", "Forte", "2022", "Red", "PQR606", 455, 1, 7},
            {"Chevrolet", "Cruze", "2019", "Blue", "STU707", 420, 1, 8},
            {"Volkswagen", "Jetta", "2021", "White", "VWX808", 470, 1, 9},
            {"Subaru", "Impreza", "2020", "Silver", "YZA909", 475, 1, 10},
            {"BMW", "320i", "2022", "Black", "BWM010", 700, 1, 11},
            {"Mercedes", "C200", "2022", "White", "MRD020", 750, 1, 12}
        };
    }

    loadCustomersFromTextFile(customers, "customers_data.txt");

    cout << "\t\t\tWelcome to Joey's Rental Service (Employee Console)\t\t\t" << endl;

    int choice;
    do {
        cout << "\nMain Menu:\n";
        cout << "1. View Available Cars\n";
        cout << "2. View All Cars\n";
        cout << "3. Process a Rental\n";
        cout << "4. Return a Rental\n";
        cout << "5. View All Rented Cars\n";
        cout << "6. View All Customers\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            cout << "\nAvailable Cars:\n";
            for (int i = 0; i < cars.size(); ++i) {
                if (cars[i].availability == 1) {
                    displaycar(cars[i]);
                }
            }
            break;
        }
        case 2: {
            cout << "\nAll Cars:\n";
            for (int i = 0; i < cars.size(); ++i) {
                displaycar(cars[i]);
            }
            break;
        }
        case 3: {
            customer c;
            cout << "\nPlease enter the customer's first name:\n";
            cin >> c.first_name;
            cout << "\nPlease enter the customer's last name:\n";
            cin >> c.last_name;
            cout << "\nPlease enter the customer's phone number:\n";
            cin >> c.phone_num;

            int carId;
            int carIndex;
            do {
                cout << "\nPlease enter the ID for the car the customer will rent:\n";
                cin >> carId;
                carIndex = findCarById(cars, carId);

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

            cout << "Rental recorded. Customer should proceed to pick up the car.\n";
            saveCarsToTextFile(cars, "cars_data.txt");
            saveCustomersToTextFile(customers, "customers_data.txt");
            break;
        }
        case 4: {
            int carId;
            cout << "\nPlease enter the ID of the car to return:\n";
            cin >> carId;
            int carIndex = findCarById(cars, carId);
            if (carIndex == -1) {
                cout << "Car not found.\n";
            }
            else if (cars[carIndex].availability == 1) {
                cout << "This car is not currently rented.\n";
            }
            else {
                cars[carIndex].availability = 1;
                int custIndex = findCustomerByRentedCarId(customers, carId);
                if (custIndex != -1) {
                    customers.erase(customers.begin() + custIndex);
                }
                cout << "Car returned successfully.\n";
                saveCarsToTextFile(cars, "cars_data.txt");
                saveCustomersToTextFile(customers, "customers_data.txt");
            }
            break;
        }
        case 5: {
            cout << "\nRented Cars:\n";
            for (int i = 0; i < cars.size(); ++i) {
                if (cars[i].availability == 0) {
                    displaycar(cars[i]);
                    int custIndex = findCustomerByRentedCarId(customers, cars[i].id);
                    if (custIndex != -1) {
                        cout << "Rented by: " << customers[custIndex].first_name << " " << customers[custIndex].last_name
                            << " (Phone: " << customers[custIndex].phone_num << ")\n";
                    }
                }
            }
            break;
        }
        case 6: {
            cout << "\nAll Customers:\n";
            if (customers.empty()) {
                cout << "No customers found.\n";
            }
            else {
                for (int i = 0; i < customers.size(); ++i) {
                    displayCustomer(customers[i], cars);
                    cout << endl;
                }
            }
            break;
        }
        case 7: {
            cout << "Exiting program.\n";
            break;
        }
        default: {
            cout << "Invalid choice. Please try again.\n";
            break;
        }
        }
    } while (choice != 7);

    return 0;
}