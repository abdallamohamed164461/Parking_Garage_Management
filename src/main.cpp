/*
 * File: main.cpp
 * Author: Abdalla
 * Purpose: Main menu for Parking Garage Management System.
 */

#include <iostream>
#include <cstring>
#include "Garage.h"

using namespace std;

// Build path to data/garage_data.txt next to the executable
void buildDataFilePath(const char* exePath, char* outPath, int maxLen) {
    const char* lastSlash = strrchr(exePath, '/');
    if (lastSlash != nullptr) {
        int dirLen = lastSlash - exePath + 1;
        if (dirLen + 22 < maxLen) { // 22 = length of "data/garage_data.txt" + '\0'
            strncpy(outPath, exePath, dirLen);
            outPath[dirLen] = '\0';
            strcat(outPath, "data/garage_data.txt");
            return;
        }
    }
    strcpy(outPath, "data/garage_data.txt");
}

// Display the main menu
void showMenu() {
    cout << "\n====================================\n";
    cout << "     PARKING GARAGE MANAGEMENT\n";
    cout << "====================================\n";
    cout << "1. Park a car\n";
    cout << "2. Remove a car\n";
    cout << "3. Search for a car\n";
    cout << "4. Display garage\n";
    cout << "5. Display history\n";
    cout << "6. Search history by plate\n";
    cout << "7. Delete history record\n";
    cout << "8. Show statistics\n";
    cout << "9. Save data\n";
    cout << "10. Load data\n";
    cout << "0. Exit\n";
    cout << "====================================\n";
}

// Read a plate number
void readPlate(char plate[], int size) {
    cout << "Enter plate number: ";
    cin.getline(plate, size);
}

// Main function
int main(int argc, char* argv[]) {

    char DATA_FILE[512];
    if (argc > 0) {
        buildDataFilePath(argv[0], DATA_FILE, sizeof(DATA_FILE));
    } else {
        strcpy(DATA_FILE, "data/garage_data.txt");
    }

    Garage garage;

    // Load saved data
    if (!garage.load(DATA_FILE)) {
        cout << "Warning: Could not load saved data.\n";
    }

    int choice;
    char plate[64];

    while (true) {

        showMenu();

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        // Remove newline left by cin
        cin.ignore(10000, '\n');

        switch (choice) {

            case 1:
                readPlate(plate, sizeof(plate));
                garage.parkCar(plate);
                break;

            case 2:
                readPlate(plate, sizeof(plate));
                garage.removeCar(plate);
                break;

            case 3:
                readPlate(plate, sizeof(plate));
                garage.searchCar(plate);
                break;

            case 4:
                garage.displayAll();
                break;

            case 5:
                cout << "\n========== HISTORY ==========\n";
                garage.displayHistory();
                break;

            case 6:
                readPlate(plate, sizeof(plate));
                garage.searchHistory(plate);
                break;

            case 7: {
                cout << "\n========== HISTORY ==========\n";
                garage.displayHistory();

                int recordNumber;

                cout << "Enter record number to delete: ";

                if (!(cin >> recordNumber)) {
                    cout << "Invalid record number.\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                    break;
                }

                cin.ignore(10000, '\n');

                garage.deleteHistoryRecord(recordNumber);
                break;
            }

            case 8:
                garage.showStatistics();
                break;

            case 9:
                garage.save(DATA_FILE);
                break;

            case 10:
                garage.load(DATA_FILE);
                break;

            case 0:
                if (garage.save(DATA_FILE)) {
                    cout << "Data saved. Goodbye!\n";
                } else {
                    cout << "Goodbye!\n";
                }
                return 0;

            default:
                cout << "Invalid choice. Choose from 0 to 10.\n";
        }
    }

    return 0;
}
