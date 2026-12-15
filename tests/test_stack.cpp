// test_stack.cpp - Hussin
// tests for the Stack class (Zone B)

#include <iostream>
#include <cstring>
#include "../src/Stack.h"

int passed = 0;
int failed = 0;

// prints PASS or FAIL for one check
void check(const char* name, bool condition) {
    if (condition) {
        std::cout << "PASS: " << name << std::endl;
        passed++;
    } else {
        std::cout << "FAIL: " << name << std::endl;
        failed++;
    }
}

// makes a car with the given plate
Car makeCar(const char* plate) {
    Car c;
    strcpy(c.plate, plate);
    c.entryTime = 0;
    return c;
}



int main() {
    // test 1: new stack is empty
    Stack s;
    check("new stack is empty", s.isEmpty());
    check("new stack size is 0", s.size() == 0);
    check("new stack is not full", !s.isFull());
    check("capacity is 5", s.getCapacity() == LANE_CAPACITY);

    Car out;
    check("pop on empty returns false", !s.pop(out));
    check("peek on empty returns false", !s.peek(out));

    // test 2: push
    check("push first car", s.push(makeCar("AAA111")));
    check("size is 1 after push", s.size() == 1);
    check("stack is not empty after push", !s.isEmpty());

      // test 3: peek and pop keep LIFO order
    s.push(makeCar("BBB222"));
    s.push(makeCar("CCC333"));
    check("size is 3", s.size() == 3);
    check("peek gives the top car", s.peek(out) && strcmp(out.plate, "CCC333") == 0);
    check("peek does not remove", s.size() == 3);
    check("pop gives the last car pushed", s.pop(out) && strcmp(out.plate, "CCC333") == 0);
    check("pop gives the next car", s.pop(out) && strcmp(out.plate, "BBB222") == 0);
    check("size is 1 after two pops", s.size() == 1);

    // test 4: fill the stack until it is full
    s.push(makeCar("BBB222"));
    s.push(makeCar("CCC333"));
    s.push(makeCar("DDD444"));
    s.push(makeCar("EEE555"));
    check("stack is full with 5 cars", s.isFull() && s.size() == 5);
    check("push on full returns false", !s.push(makeCar("FFF666")));
    check("size stays 5 after failed push", s.size() == 5);

    // test 5: findByPlate (0 = top)
    check("top car depth is 0", s.findByPlate("EEE555") == 0);
    check("bottom car depth is 4", s.findByPlate("AAA111") == 4);
    check("missing plate returns -1", s.findByPlate("ZZZ999") == -1);

    // test 6: getAt (0 = bottom)
    check("getAt 0 is the bottom car", s.getAt(0, out) && strcmp(out.plate, "AAA111") == 0);
    check("getAt 4 is the top car", s.getAt(4, out) && strcmp(out.plate, "EEE555") == 0);
    check("getAt 5 returns false", !s.getAt(5, out));
    check("getAt -1 returns false", !s.getAt(-1, out));

    s.display();

    // test 7: clear
    s.clear();
    check("clear makes the stack empty", s.isEmpty() && s.size() == 0);
    check("pop after clear returns false", !s.pop(out));
    check("find after clear returns -1", s.findByPlate("AAA111") == -1);
    s.display();

    // test 8: push and pop 1000 times
    bool loopOk = true;
    for (int i = 0; i < 1000; i++) {
        if (!s.push(makeCar("LOOP01"))) loopOk = false;
        if (!s.pop(out)) loopOk = false;
    }
    check("push and pop 1000 times", loopOk && s.isEmpty());

    // test 9: stack with a different capacity
    Stack small(2);
    check("small stack capacity is 2", small.getCapacity() == 2);
    small.push(makeCar("SMALL1"));
    small.push(makeCar("SMALL2"));
    check("small stack is full after 2 pushes", small.isFull());
    check("third push on small stack returns false", !small.push(makeCar("SMALL3")));

    std::cout << "Passed: " << passed << "  Failed: " << failed << std::endl;
    return 0;
}