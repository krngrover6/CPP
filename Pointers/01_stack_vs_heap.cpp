// Module 1, Lesson 1: Stack vs Heap
// Compile: g++ -std=c++17 01_stack_vs_heap.cpp -o 01_stack_vs_heap
// Run:     ./01_stack_vs_heap

#include <iostream>
using namespace std;

void stackExample() {
    // These variables live on the STACK
    // They are automatically destroyed when this function ends
    int health = 100;
    float speed = 600.0f;
    char grade = 'A';

    cout << "=== STACK Variables ===" << endl;
    cout << "health = " << health << "  (address: " << &health << ")" << endl;
    cout << "speed  = " << speed  << "  (address: " << &speed  << ")" << endl;
    cout << "grade  = " << grade  << "  (address: " << (void*)&grade << ")" << endl;
    cout << endl;

    // Notice: addresses are CLOSE together (stack is contiguous)
    // Notice: we never said "delete health" -- it's automatic!
}

void heapExample() {
    // These variables live on the HEAP
    // We use 'new' to allocate them manually
    int* health = new int(100);         // allocate an int on heap, set it to 100
    float* speed = new float(600.0f);   // allocate a float on heap

    cout << "=== HEAP Variables ===" << endl;
    cout << "health value = " << *health << "  (address: " << health << ")" << endl;
    cout << "speed value  = " << *speed  << "  (address: " << speed  << ")" << endl;
    cout << endl;

    // Notice: addresses are FAR apart (heap is scattered)

    // WE MUST clean up heap memory ourselves!
    delete health;
    delete speed;
    cout << "Heap memory freed! (if we forgot, that's a memory leak)" << endl;
}

int main() {
    cout << "--- C++ Memory: Stack vs Heap ---" << endl << endl;

    stackExample();
    // At this point, health, speed, grade from stackExample are GONE
    // They were automatically destroyed. This is the beauty of the stack.

    heapExample();
    // We had to manually delete. If we forgot, the memory would leak
    // until the program ends.

    cout << endl;
    cout << "=== Key Takeaways ===" << endl;
    cout << "1. Stack = fast, automatic, small" << endl;
    cout << "2. Heap  = slower, manual, large" << endl;
    cout << "3. In Unreal: UObjects live on heap (managed by GC)" << endl;
    cout << "4. Local variables (int, float) = stack" << endl;

    return 0;
}
