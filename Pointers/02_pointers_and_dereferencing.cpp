// Module 1, Lesson 2: Pointers, Dereferencing & Null Checks
// Compile: g++ -std=c++17 02_pointers_and_dereferencing.cpp -o 02_pointers
// Run:     ./02_pointers

#include <iostream>
using namespace std;

int main() {
    cout << "--- Lesson 2: Pointers & Dereferencing ---" << endl << endl;

    // ========================
    // PART 1: The & operator (Address-of)
    // ========================
    int health = 100;

    cout << "health value   = " << health << endl;
    cout << "health address = " << &health << endl;
    //                              ^
    //                              & means "give me the ADDRESS of this variable"
    cout << endl;

    // ========================
    // PART 2: Storing an address in a pointer
    // ========================
    int* ptr = &health;    // ptr now holds the ADDRESS of health
    //   ^       ^
    //   |       & = "address of health"
    //   * = "this variable holds an address"

    cout << "ptr (the address it holds) = " << ptr << endl;
    cout << "ptr == &health?  " << (ptr == &health ? "YES" : "NO") << endl;
    cout << endl;

    // ========================
    // PART 3: Dereferencing with * (follow the address)
    // ========================
    cout << "*ptr (value at that address) = " << *ptr << endl;
    //                                          ^
    //                                          * here means "GO to the address, GET the value"
    //                                          This is DIFFERENT from int* (declaration)

    // Change the value THROUGH the pointer
    *ptr = 75;    // "go to the address ptr holds, set the value to 75"
    cout << "After *ptr = 75:" << endl;
    cout << "  *ptr   = " << *ptr << endl;
    cout << "  health = " << health << endl;   // health also changed! Same memory!
    cout << endl;

    // ========================
    // PART 4: Two meanings of *
    // ========================
    // MEANING 1: In a DECLARATION → "this is a pointer"
    //    int* ptr = &health;
    //
    // MEANING 2: In an EXPRESSION → "dereference" (go get the value)
    //    *ptr = 75;
    //    cout << *ptr;
    //
    // Same symbol, two different meanings depending on context!

    cout << "=== The * symbol ===" << endl;
    cout << "int* ptr  → declaration (ptr is a pointer)" << endl;
    cout << "*ptr      → expression (get value at address)" << endl;
    cout << endl;

    // ========================
    // PART 5: nullptr and null checks
    // ========================
    int* enemy = nullptr;    // pointer that points to NOTHING
    //              ^
    //              nullptr = "I don't point anywhere yet"

    cout << "=== Null Checks ===" << endl;
    cout << "enemy = " << enemy << "  (nullptr = 0 = nothing)" << endl;

    // DANGEROUS: dereferencing nullptr will CRASH your program!
    // cout << *enemy;    // NEVER DO THIS → crash (segfault)

    // SAFE: always check before dereferencing
    if (enemy != nullptr) {
        cout << "Enemy health = " << *enemy << endl;
    } else {
        cout << "enemy is null, can't dereference!" << endl;
    }

    // Shorter way to null-check (idiomatic C++)
    if (enemy) {
        cout << "Enemy exists!" << endl;
    } else {
        cout << "Enemy is null (if-check failed)" << endl;
    }
    cout << endl;

    // Now give it a value
    int bossHealth = 500;
    enemy = &bossHealth;

    if (enemy) {
        cout << "Enemy now points to: " << *enemy << endl;
    }

    // ========================
    // PART 6: Pointer to heap (new) vs pointer to stack (&)
    // ========================
    cout << endl << "=== Stack pointer vs Heap pointer ===" << endl;

    int stackVal = 42;
    int* stackPtr = &stackVal;       // points to stack variable

    int* heapPtr = new int(99);      // points to heap memory

    cout << "stackPtr → " << *stackPtr << "  (stack)" << endl;
    cout << "heapPtr  → " << *heapPtr  << "  (heap)" << endl;

    // stackPtr: do NOT delete (stack cleans itself)
    // heapPtr:  MUST delete (you allocated with new)
    delete heapPtr;
    // delete stackPtr;   // NEVER do this → crash! You didn't 'new' it.

    cout << endl;
    cout << "=== Key Takeaways ===" << endl;
    cout << "1. &variable  → gives the address" << endl;
    cout << "2. int* ptr   → ptr holds an address (declaration)" << endl;
    cout << "3. *ptr       → follow the address, get/set value (expression)" << endl;
    cout << "4. nullptr    → pointer that points to nothing" << endl;
    cout << "5. ALWAYS null-check before dereferencing" << endl;
    cout << "6. Only delete what you 'new'" << endl;

    return 0;
}
