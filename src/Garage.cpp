/*
 * File: Garage.cpp
 * Author: Abdalla
 * Purpose: Connect all data structures and manage the garage.
 */

#include "Garage.h"
#include "FileManager.h"

#include <iostream>
#include <iomanip>
#include <cstring>
#include <cctype>
#include <ctime>

using namespace std;


Garage::Garage(){
    // Default constructors initialize all data structures.
}

Garage::~Garage(){
    // Each data structure has its own destructor.
}


// Check if the plate is valid.
bool Garage::isValidPlate(const char* plate){
    if (plate == nullptr){
        return false;
    }

    int length = strlen(plate);

    if (length < 1 || length > PLATE_LEN - 1){
        return false;
    }

    for (int i = 0; i < length; i++) {
        char ch = plate[i];          

            bool isLetter = false;
            bool isDigit  = false;
            bool isDash   = false;

                if ((ch >= 'A' && ch <= 'Z') ||
                    (ch >= 'a' && ch <= 'z')){
                    isLetter = true;
                }

                if (ch >= '0' && ch <= '9') {
                    isDigit = true;
                }

                if (ch == '-') {
                    isDash = true;
                }

        if (isLetter == false &&
            isDigit  == false  && 
            isDash   == false)
            {
            return false;
            }
    }

return true;
}


// Convert all letters to uppercase.
void Garage::normalizePlate(const char* in, char* out){
    int i = 0;

    // copy the plate character by character
    while (in[i] != '\0' && i < PLATE_LEN - 1){ // عايز اخد الحروف بس 
        char ch = in[i];

            if (ch >= 'a' && ch <= 'z'){
                ch = ch - 32; // بنحولهم لحروف كبيره بس
            }

        out[i] = ch;
        i++;
    }

// end the new text with '\0' 
out[i] = '\0';
}


// Check if the car already exists.
bool Garage::isPlateInGarage(const char* plate) const{
    // هنا هو بيروح لكل الاماكن يدور علي العربيه دي
    if (zoneA.findByPlate(plate) != -1){
        return true;
    }

    if (zoneB.findByPlate(plate) != -1){
        return true;
    }

    if (waiting.findByPlate(plate) != -1){
        return true;
    }

    return false;
}


// Try to park the car in Zone A, then Zone B.
bool Garage::placeCar(const Car& c){
    int slotIndex;

    if (zoneA.park(c, slotIndex)){
        cout << "Car " << c.plate
            << " parked in Zone A, slot " << slotIndex << endl;

        return true;
    }

    if (zoneB.push(c)){
        cout << "Car " << c.plate
            << " parked in Zone B." << "\n";

        return true;
    }

return false;
}


// Calculate parking fee.
double Garage::calculateFee(time_t entry, time_t exitTime) const{
    time_t seconds = exitTime - entry;

    if (seconds < 0){
        seconds = 0;
    }
// كسر الساعه ، بيتحسب ساعه يا محترم ، دا الي عندي مش عجبك شوف جراج تاني
    int hours = (seconds + 3599) / 3600;

    if (hours < 1){
        hours = 1;
    }

    return hours * FEE_PER_HOUR;
}


// Remove a car from the Stack, even if it is not at the top.
bool Garage::removeFromLane(const char* plate, Car& out, int& movedCars){
    movedCars = 0;

    int depth = zoneB.findByPlate(plate);

        if (depth == -1){
            return false;
        }

    Stack temp;
    Car car;

    // Move cars above the target to the temporary stack.
    for (int i = 0; i < depth; i++){
        if (zoneB.pop(car)){
            temp.push(car);
            movedCars++;
        }
    }

    // Remove the target car.
    if (!zoneB.pop(out)){
        return false;
    }

    // Return the other cars to the original stack.
    while (temp.pop(car)){
        zoneB.push(car);
    }

return true;
}



// Move waiting cars into available parking spaces.
void Garage::promoteFromQueue(){
    while (!waiting.isEmpty()){
        if (zoneA.isFull() && zoneB.isFull()){
            break;
        }

        Car car;
        // علشان لو الطابور فاضي يمحترم
        if (!waiting.dequeue(car)){
            break;
        }

        // Parking time starts when the car enters the garage.
        car.entryTime = time(nullptr); // نحسب وقت بقا الشغل شغل 

        cout<< "Car " << car.plate
            << " is leaving the waiting line." << endl;

        placeCar(car);
    }
}


bool Garage::parkCar(const char* plateInput){
    // Check the plate.
    if (!isValidPlate(plateInput)){
        cout << "Invalid plate." << endl;
        return false;
    }

    Car car;

    normalizePlate(plateInput, car.plate);

    // Check for duplicate cars.
    if (isPlateInGarage(car.plate)){
        cout << "This car already exists." << endl;
        return false;
    }

    car.entryTime = time(nullptr);

    // Try Zone A and Zone B.
    if (placeCar(car)){
        return true;
    }

    // If both zones are full, use the waiting queue.
    if (waiting.enqueue(car)){
        cout << "Car added to waiting line." << "\n";
        return true;
    }

    cout << "Garage and waiting line are full." << "\n";
    cout << "حقك عليا علي راسي يمحترم والله بس روح مفيش مكان بقا " << "\n";

return false;
}


// ================= REMOVE CAR =================

bool Garage::removeCar(const char* plateInput)
{
    if (!isValidPlate(plateInput))
    {
        cout << "Invalid plate." << endl;
        return false;
    }

    char plate[PLATE_LEN];

    normalizePlate(plateInput, plate);

    Car car;

    char zone = ' ';
    int movedCars = 0;

    // Search in Zone A.
    if (zoneA.removeByPlate(plate, car))
    {
        zone = 'A';
    }

    // Search in Zone B.
    else if (removeFromLane(plate, car, movedCars))
    {
        zone = 'B';
    }

    // Search in waiting line.
    else if (waiting.removeByPlate(plate, car))
    {
        zone = 'Q';
    }

    else
    {
        cout << "Car not found." << endl;
        return false;
    }

    // Create history record.
    Record record;

    strcpy(record.plate, car.plate);

    record.entryTime = car.entryTime;
    record.exitTime = time(nullptr);
    record.zone = zone;

    if (zone == 'Q')
    {
        record.fee = 0;
    }
    else
    {
        record.fee = calculateFee(record.entryTime, record.exitTime);
    }

    // Add the record to history.
    if (!history.append(record))
    {
        cout << "Could not save history record." << endl;
    }

    // Print receipt.
    cout << "\n========== RECEIPT ==========" << endl;

    cout << "Plate: " << record.plate << endl;

    cout << "Zone: " << zone << endl;

    cout << "Entry time: " << ctime(&record.entryTime);

    cout << "Exit time: " << ctime(&record.exitTime);

    cout << "Fee: " << fixed << setprecision(2)
         << record.fee << endl;

    cout << "=============================" << endl;

    if (zone == 'B' && movedCars > 0)
    {
        cout << movedCars
             << " cars were moved to let this car out." << endl;
    }

    // Promote a waiting car if a real parking space is free.
    if (zone != 'Q')
    {
        promoteFromQueue();
    }

    return true;
}


// ================= SEARCH CAR =================

void Garage::searchCar(const char* plateInput) const
{
    if (!isValidPlate(plateInput))
    {
        cout << "Invalid plate." << endl;
        return;
    }

    char plate[PLATE_LEN];

    normalizePlate(plateInput, plate);

    int position;

    position = zoneA.findByPlate(plate);

    if (position != -1)
    {
        cout << "Car found in Zone A, slot "
             << position << endl;
        return;
    }

    position = zoneB.findByPlate(plate);

    if (position != -1)
    {
        cout << "Car found in Zone B." << endl;
        cout << position << " cars are in front of it." << endl;
        return;
    }

    position = waiting.findByPlate(plate);

    if (position != -1)
    {
        cout << "Car found in waiting line, position "
             << position + 1 << endl;
        return;
    }

    cout << "Car not found." << endl;
}


// ================= DISPLAY =================

void Garage::displayAll() const
{
    cout << "\n===== ZONE A =====" << endl;
    zoneA.display();

    cout << "\n===== ZONE B =====" << endl;
    zoneB.display();

    cout << "\n===== WAITING LINE =====" << endl;
    waiting.display();
}


void Garage::displayHistory() const
{
    history.display();
}


// Search for previous visits.
void Garage::searchHistory(const char* plateInput) const
{
    if (!isValidPlate(plateInput))
    {
        cout << "Invalid plate." << endl;
        return;
    }

    char plate[PLATE_LEN];

    normalizePlate(plateInput, plate);

    int result = history.search(plate);

    if (result == 0)
    {
        cout << "No history found." << endl;
    }
}


// Delete a history record.
bool Garage::deleteHistoryRecord(int index)
{
    if (history.removeAt(index))
    {
        cout << "History record deleted." << endl;
        return true;
    }

    cout << "Invalid record index." << endl;
    return false;
}


// ================= STATISTICS =================

void Garage::showStatistics() const
{
    cout << "\n===== GARAGE STATISTICS =====" << endl;

    cout << "Zone A: "
         << zoneA.size() << "/"
         << zoneA.getCapacity() << endl;

    cout << "Zone B: "
         << zoneB.size() << "/"
         << zoneB.getCapacity() << endl;

    cout << "Waiting: "
         << waiting.size() << "/"
         << waiting.getCapacity() << endl;

    cout << "Finished visits: "
         << history.size() << endl;

    cout << "Total revenue: "
         << fixed << setprecision(2)
         << history.totalRevenue() << endl;

    cout << "=============================" << endl;
}


// ================= SAVE =================

bool Garage::save(const char* filename) const
{
    if (FileManager::saveAll(filename, zoneA, zoneB, waiting, history))
    {
        cout << "Data saved successfully." << endl;
        return true;
    }

    cout << "Error saving data." << endl;
    return false;
}


// ================= LOAD =================

bool Garage::load(const char* filename)
{
    Car car;

    // Clear Zone A.
    for (int i = 0; i < zoneA.getCapacity(); i++)
    {
        zoneA.removeAt(i, car);
    }

    // Clear the other structures.
    zoneB.clear();
    waiting.clear();
    history.clear();

    if (FileManager::loadAll(filename, zoneA, zoneB, waiting, history))
    {
        cout << "Data loaded successfully." << endl;
        return true;
    }

    cout << "Error loading data." << endl;
    return false;
}
