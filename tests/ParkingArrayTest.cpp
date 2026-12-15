#include <iostream>
#include <cstring>
#include <ctime>
#include "../src/ParkingArray.h"

using namespace std;

int main(){

    ParkingArray parking(3);


    Car car1;
    // string copy
    strcpy(car1.plate, "ABC123");
    car1.entryTime = time(nullptr);
    
    Car car2;
    strcpy(car2.plate, "XYZ456");
    car2.entryTime = time(nullptr);

    int slotIndex;

    // Test 1: Park first car
    if (parking.park(car1, slotIndex)){
        cout << "Car 1 parked at slot: " << slotIndex << endl;
    }
    else{
        cout << "Failed to park car 1" << endl;
    }

    // Test 2: Park second car
    if (parking.park(car2, slotIndex)){
        cout << "Car 2 parked at slot: " << slotIndex << endl;
    }else{
        cout << "Failed to park car 2" << endl;
    }

    // Test 3: Search for a car
    int index = parking.findByPlate("XYZ456");

    cout << "Car XYZ456 found at slot: " << index << endl;

    // Test 4: Get car data without removing it
    Car temp;

    if (parking.getAt(0, temp)){
        cout << "Car at slot 0: " << temp.plate << endl;
    }

    // Test 5: Remove a car
    Car removedCar;

    if (parking.removeAt(0, removedCar)){
        cout << "Removed car: " << removedCar.plate << endl;
    }

    // Test 6: Display parking
    cout << "\nFinal parking status:\n";
    parking.display();
    cout <<"\n";
    cout << "Current size: " << parking.size() << endl;
    cout << "Is empty? " << parking.isEmpty() << endl;
    cout << "Is full? " << parking.isFull() << endl;

    /* output :
        Car 1 parked at slot: 0
        Car 2 parked at slot: 1
        Car XYZ456 found at slot: 1
        Car at slot 0: ABC123
        Removed car: ABC123

        Final parking status:
        
        ========== ZONE A ==========
        Slot 0: FREE
        Slot 1: XYZ456
        Slot 2: FREE
        ----------------------------
        Occupied slots: 1/3
        Current size: 1
        Is empty? 0
        Is full? 0
    
    */
    return 0;
}
