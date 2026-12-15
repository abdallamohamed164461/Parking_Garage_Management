
#include <iostream>
#include <cstring>
#include "../src/Queue.h"

using namespace std;

int main() {

    Queue waiting(3);

    Car car1 = {"ABC123", time(nullptr)};
    Car car2 = {"XYZ456", time(nullptr)};
    Car car3 = {"DEF789", time(nullptr)};

    cout << "Adding cars:\n";

    cout << waiting.enqueue(car1) << endl;
    cout << waiting.enqueue(car2) << endl;
    cout << waiting.enqueue(car3) << endl;

    cout << "\nDisplay Queue:\n";
    waiting.display();

    cout << "\nTrying to add fourth car:\n";

    Car car4 = {"GHI111", time(nullptr)};

    cout << waiting.enqueue(car4) << endl;

    cout << "\nRemoving first car:\n";

    Car removed;

    if (waiting.dequeue(removed)) {
        cout << "Removed: " << removed.plate << endl;
    }

    cout << "\nQueue after removal:\n";
    waiting.display();

    cout << "\nSearching for XYZ456:\n";

    cout << waiting.findByPlate("XYZ456") << endl;

    cout << "\nRemoving DEF789:\n";

    if (waiting.removeByPlate("DEF789", removed)) {
        cout << "Removed: " << removed.plate << endl;
    }

    waiting.display();

    return 0;
}
