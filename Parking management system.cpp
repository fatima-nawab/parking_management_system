#include <iostream>
#include <iomanip>
#include <string>
using namespace std;


const int MAX_CARS = 10;
const int MAX_BIKES = 15;
const int MAX_TRUCKS = 3;


string carSlots[MAX_CARS];
int carEntryTime[MAX_CARS];

string bikeSlots[MAX_BIKES];
int bikeEntryTime[MAX_BIKES];

string truckSlots[MAX_TRUCKS];
int truckEntryTime[MAX_TRUCKS];

const int CAR_FEE = 2;
const int BIKE_FEE = 1;
const int TRUCK_FEE = 3;

int calculateTimeDifference(int entryTime, int exitTime) {
    if (exitTime < entryTime) {
        exitTime += 24;
    }
    return exitTime - entryTime;
}

bool parkVehicle(string slots[], int entryTimeArr[], int maxSlots, string license, int entryTime) {
    for (int i = 0; i < maxSlots; ++i) {
        if (slots[i].empty()) { 
            slots[i] = license;
            entryTimeArr[i] = entryTime;
            return true; 
        }
    }
    return false; 
}

int removeVehicle(string slots[], int entryTimeArr[], int maxSlots, string license, int exitTime, int feePerHour) {
    for (int i = 0; i < maxSlots; ++i) {
        if (slots[i] == license) { 
            int parkedHours = calculateTimeDifference(entryTimeArr[i], exitTime);
            int fee = parkedHours * feePerHour;
            slots[i].clear();
            entryTimeArr[i] = 0;
            return fee; 
        }
    }
    return -1; 
}

void displayStatus(string slots[], int maxSlots, const string &vehicleType) {
    cout << "\n" << vehicleType << " Parking Slots:\n";
    for (int i = 0; i < maxSlots; ++i) {
        if (slots[i].empty()) {
            cout << "Slot " << i + 1 << ": Available\n";
        } else {
            cout << "Slot " << i + 1 << ": Occupied by " << slots[i] << "\n";
        }
    }
}

int main() {
    int choice;

    do {
        cout << "\nParking Management System\n";
        cout << "1. Park a Vehicle\n";
        cout << "2. Remove a Vehicle\n";
        cout << "3. Display Parking Lot Status\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) { 
            string type, license;
            int hour;
            cout << "Enter vehicle type (car/bike/truck): ";
            cin >> type;
            cout << "Enter license plate number: ";
            cin >> license;
            cout << "Enter entry time (hour, 0-23): ";
            cin >> hour;

            if (hour < 0 || hour > 23) {
                cout << "Invalid time entered! Please try again.\n";
                continue;
            }

            bool success = false;
            if (type == "car") {
                success = parkVehicle(carSlots, carEntryTime, MAX_CARS, license, hour);
            } else if (type == "bike") {
                success = parkVehicle(bikeSlots, bikeEntryTime, MAX_BIKES, license, hour);
            } else if (type == "truck") {
                success = parkVehicle(truckSlots, truckEntryTime, MAX_TRUCKS, license, hour);
            } else {
                cout << "Invalid vehicle type!\n";
            }

            if (success) {
                cout << "Vehicle parked successfully!\n";
            } else {
                cout << "No slots available for " << type << "s.\n";
            }
        } else if (choice == 2) { 
            string type, license;
            int hour;
            cout << "Enter vehicle type (car/bike/truck): ";
            cin >> type;
            cout << "Enter license plate number: ";
            cin >> license;
            cout << "Enter exit time (hour, 0-23): ";
            cin >> hour;

            if (hour < 0 || hour > 23) {
                cout << "Invalid time entered! Please try again.\n";
                continue;
            }

            int fee = -1;
            if (type == "car") {
                fee = removeVehicle(carSlots, carEntryTime, MAX_CARS, license, hour, CAR_FEE);
            } else if (type == "bike") {
                fee = removeVehicle(bikeSlots, bikeEntryTime, MAX_BIKES, license, hour, BIKE_FEE);
            } else if (type == "truck") {
                fee = removeVehicle(truckSlots, truckEntryTime, MAX_TRUCKS, license, hour, TRUCK_FEE);
            } else {
                cout << "Invalid vehicle type!\n";
            }

            if (fee >= 0) {
                cout << "Vehicle removed successfully. Parking fee: $" << fee << "\n";
            } else {
                cout << "Vehicle not found!\n";
            }

        } else if (choice == 3) { // Display status
            displayStatus(carSlots, MAX_CARS, "Car");
            displayStatus(bikeSlots, MAX_BIKES, "Bike");
            displayStatus(truckSlots, MAX_TRUCKS, "Truck");

        } else if (choice != 4) {
            cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 4);

    cout << "Exiting Parking Management System. Goodbye!\n";
    return 0;
}

