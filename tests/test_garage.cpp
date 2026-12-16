/*
 * File: test_garage.cpp
 * Author: Abdalla
 * Purpose: Test Garage integration functions.
 */

#include <iostream>
#include "Garage.h"
#include <cstdio>
using namespace std;

int main(){
    std::remove("garage_test_data.txt");
    cout << "========== GARAGE TEST START ==========\n\n";

    Garage garage;

    int passed = 0;
    int failed = 0;

    // Helper to check test results.
    auto check = [&](const char* testName, bool result){
        if (result){
            cout << "[PASS] " << testName << endl;
            passed++;
        }else{
            cout << "[FAIL] " << testName << endl;
            failed++;
        }
    };

    // --------------------------------
    // 1. Test LOAD on a missing file.
    // --------------------------------

    cout << "\n--- TEST LOAD ---\n";

    check("Load missing file",
            garage.load("garage_test_data.txt"));

    // --------------------------------
    // 2. Test PARK CAR.
    // --------------------------------

    cout << "\n--- TEST PARK CAR ---\n";

    check("Park first car",
            garage.parkCar("ABC123"));

    check("Park second car",
            garage.parkCar("XYZ789"));

    // Duplicate plate.
    check("Reject duplicate plate",
            !garage.parkCar("ABC123"));

    // Invalid plate.
    check("Reject invalid plate",
            !garage.parkCar("AB@123"));

    // --------------------------------
    // 3. Test SEARCH CAR.
    // --------------------------------
    cout << "\n--- TEST SEARCH ---\n";

    cout << "\nSearching for ABC123:\n";
    garage.searchCar("ABC123");

    cout << "\nSearching for UNKNOWN:\n";
    garage.searchCar("UNKNOWN");

    // --------------------------------
    // 4. Test DISPLAY ALL.
    // --------------------------------
    cout << "\n--- TEST DISPLAY ALL ---\n";

    garage.displayAll();

    // --------------------------------
    // 5. Test REMOVE CAR.
    // --------------------------------
    cout << "\n--- TEST REMOVE CAR ---\n";

    check("Remove existing car",
            garage.removeCar("ABC123"));

    check("Reject removing nonexistent car",
            !garage.removeCar("UNKNOWN"));

    // --------------------------------
    // 6. Test HISTORY.
    // --------------------------------
    cout << "\n--- TEST HISTORY ---\n";

    garage.displayHistory();

    // --------------------------------
    // 7. Test STATISTICS.
    // --------------------------------
    cout << "\n--- TEST STATISTICS ---\n";

    garage.showStatistics();

    // --------------------------------
    // 8. Test SAVE.
    // --------------------------------
    cout << "\n--- TEST SAVE ---\n";

    check("Save garage data",
            garage.save("garage_test_data.txt"));

    // --------------------------------
    // 9. Test LOAD into another Garage.
    // --------------------------------
    cout << "\n--- TEST LOAD SAVED DATA ---\n";

    Garage restoredGarage;

    check("Load saved garage data",
            restoredGarage.load("garage_test_data.txt"));

    cout << "\nRestored garage:\n";
    restoredGarage.displayAll();

    cout << "\nRestored history:\n";
    restoredGarage.displayHistory();

    cout << "\nRestored statistics:\n";
    restoredGarage.showStatistics();

    // --------------------------------
    // Final Results.
    // --------------------------------
    cout << "\n========== TEST SUMMARY ==========\n";

    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;

    if (failed == 0)
        cout << "\nALL TESTS PASSED!\n";
    else
        cout << "\nSOME TESTS FAILED!\n";

    cout << "==================================\n";
    /* المفروض يطلع كدا لو تمام
        ========== GARAGE TEST START ==========

    --- TEST LOAD ---
    Data loaded successfully.
    [PASS] Load missing file

    --- TEST PARK CAR ---
    [PASS] Park first car
    [PASS] Park second car
    Duplicate plate.
    [PASS] Reject duplicate plate
    Invalid plate.
    [PASS] Reject invalid plate

    --- TEST SEARCH ---
    Searching for ABC123:
    Car found...

    Searching for UNKNOWN:
    Car not found.

    --- TEST DISPLAY ALL ---
    Zone A:
    ABC123
    XYZ789

    --- TEST REMOVE CAR ---
    [PASS] Remove existing car
    [PASS] Reject removing nonexistent car

    --- TEST HISTORY ---
    ABC123 ...

    --- TEST STATISTICS ---
    ...

    --- TEST SAVE ---
    [PASS] Save garage data

    --- TEST LOAD SAVED DATA ---
    Data loaded successfully.
    [PASS] Load saved garage data

    ========== TEST SUMMARY ==========
    Passed: 9
    Failed: 0

    ALL TESTS PASSED!
    */
    
    return 0;
}
