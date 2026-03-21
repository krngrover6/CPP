// Module 1, Lesson 5: Dangling Pointers & Memory Leaks
// Compile: g++ -std=c++17 05_dangling_pointers_and_leaks.cpp -o 05_dangling
// Run:     ./05_dangling

#include <iostream>
using namespace std;

// ========================
// PART 1: What is a DANGLING POINTER?
// ========================
// A pointer that points to memory that no longer exists.
// Like having an address to a house that was demolished.

void danglingExample() {
    cout << "=== PART 1: Dangling Pointer ===" << endl;

    int* ptr = new int(100);    // build a house, get its address
    cout << "Before delete: *ptr = " << *ptr << endl;

    delete ptr;                  // demolish the house
    // ptr still holds the old address, but the house is GONE!
    // ptr is now "dangling" -- it points to garbage/nothing

    // cout << *ptr;             // DANGEROUS! House is demolished!
    //                           // Might crash, might show garbage, unpredictable

    // THE FIX: set pointer to nullptr after deleting
    ptr = nullptr;               // "I know there's no house here anymore"

    if (ptr) {
        cout << *ptr << endl;    // this won't run -- safe!
    } else {
        cout << "ptr is null, safely avoided crash!" << endl;
    }
    cout << endl;
}

// ========================
// PART 2: Dangling pointer from a dead local variable
// ========================
int* createHealth() {
    int health = 100;       // lives on STACK, dies when function ends
    return &health;         // returning address of a DEAD variable!
    //     ^
    //     WARNING: health will be destroyed after this function returns
    //     whoever uses this address is holding a dangling pointer
}

void danglingFromStack() {
    cout << "=== PART 2: Dangling from Stack ===" << endl;

    int* ptr = createHealth();   // ptr holds address of dead variable
    // *ptr is GARBAGE now. The variable health is gone.
    // We won't print it because it's undefined behavior.

    cout << "ptr points to dead stack memory -- DANGEROUS!" << endl;
    cout << "(compiler may warn: 'address of local variable returned')" << endl;
    cout << endl;

    // THE FIX: use 'new' so it lives on the heap
    // int* createHealthFixed() {
    //     int* health = new int(100);   // heap -- survives the function
    //     return health;                // safe! caller must delete later
    // }
}

// ========================
// PART 3: What is a MEMORY LEAK?
// ========================
// You allocated memory (new) but never freed it (delete).
// Like renting a storage unit and losing the key -- you're still paying for it.

void leakExample() {
    cout << "=== PART 3: Memory Leak ===" << endl;

    int* data = new int(42);    // rent a storage unit
    cout << "Allocated: *data = " << *data << endl;

    data = new int(99);         // rent ANOTHER storage unit
    //                          // but we lost the key to the first one!
    //                          // the int(42) is LEAKED -- can never be freed

    cout << "Oops! int(42) is leaked. No way to delete it now." << endl;
    cout << endl;

    // THE FIX:
    cout << "The correct way:" << endl;
    int* fixed = new int(42);
    cout << "  allocated: " << *fixed << endl;
    delete fixed;                // free the old one FIRST
    fixed = new int(99);         // THEN allocate new one
    cout << "  replaced:  " << *fixed << endl;
    delete fixed;                // clean up at the end
    cout << "  no leak!" << endl;
    cout << endl;

    // Clean up data from the leak example
    delete data;   // we can only free the second one (99). The 42 is gone forever.
}

// ========================
// PART 4: Leak in a function (very common mistake)
// ========================
void processData() {
    int* buffer = new int[100];   // allocate array of 100 ints

    // ... do some work ...

    // Oops! Function ends without delete[]
    // All 100 ints are LEAKED

    // THE FIX: always clean up before returning
    delete[] buffer;    // delete[] for arrays, delete for single items
}

void functionLeakExample() {
    cout << "=== PART 4: Leak in Functions ===" << endl;

    // If processData() didn't have delete[], calling it 1000 times
    // would leak 1000 * 100 * 4 bytes = 400KB of memory!
    // In a game running at 60fps, that adds up FAST.

    processData();   // our version is fixed
    cout << "processData() cleaned up properly" << endl;
    cout << endl;
}

// ========================
// PART 5: Common patterns that cause problems
// ========================
void commonMistakes() {
    cout << "=== PART 5: Common Mistakes ===" << endl;
    cout << endl;

    cout << "MISTAKE 1: Delete and still use" << endl;
    cout << "  int* p = new int(5);" << endl;
    cout << "  delete p;" << endl;
    cout << "  cout << *p;    // CRASH! dangling pointer" << endl;
    cout << "  FIX: p = nullptr; after delete" << endl;
    cout << endl;

    cout << "MISTAKE 2: Forget to delete" << endl;
    cout << "  int* p = new int(5);" << endl;
    cout << "  // function ends... p is gone, memory leaked" << endl;
    cout << "  FIX: always delete before losing the pointer" << endl;
    cout << endl;

    cout << "MISTAKE 3: Delete twice" << endl;
    cout << "  int* p = new int(5);" << endl;
    cout << "  delete p;" << endl;
    cout << "  delete p;    // CRASH! double delete" << endl;
    cout << "  FIX: p = nullptr; (deleting nullptr is safe)" << endl;
    cout << endl;

    cout << "MISTAKE 4: Delete stack memory" << endl;
    cout << "  int x = 5;" << endl;
    cout << "  int* p = &x;" << endl;
    cout << "  delete p;    // CRASH! x is on stack, not heap" << endl;
    cout << "  FIX: only delete what you 'new'" << endl;
    cout << endl;
}

int main() {
    cout << "--- Lesson 5: Dangling Pointers & Memory Leaks ---" << endl << endl;

    danglingExample();
    danglingFromStack();
    leakExample();
    functionLeakExample();
    commonMistakes();

    cout << "=== Golden Rules ===" << endl;
    cout << "1. Every 'new' needs a 'delete'" << endl;
    cout << "2. Every 'new[]' needs a 'delete[]'" << endl;
    cout << "3. After delete, set pointer to nullptr" << endl;
    cout << "4. Never return address of a local variable" << endl;
    cout << "5. Never delete stack memory" << endl;
    cout << "6. Never delete the same pointer twice" << endl;
    cout << "7. In Unreal: GC handles UObjects, so you rarely delete manually!" << endl;

    return 0;
}
