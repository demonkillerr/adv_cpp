#include <iostream>
#include <string>

using namespace std;

int main() {
    // ============================================
    // 1. BASIC POINTER CONCEPTS
    // ============================================
    cout << "=== Basic Pointers ===" << endl;
    
    int value = 42;
    int* ptr = &value;  // ptr stores the address of value
    
    cout << "Value: " << value << endl;
    cout << "Address of value: " << &value << endl;
    cout << "Pointer ptr: " << ptr << endl;
    cout << "Dereferenced ptr: " << *ptr << endl;
    
    *ptr = 100;  // Modify value through pointer
    cout << "Modified value: " << value << endl << endl;
    
    // ============================================
    // 2. DYNAMIC MEMORY ALLOCATION (new/delete)
    // ============================================
    cout << "=== Dynamic Memory Allocation ===" << endl;
    
    // Allocate single object on heap
    int* heapInt = new int;      // Allocate uninitialized int
    *heapInt = 55;
    cout << "Heap int: " << *heapInt << endl;
    delete heapInt;              // Must free memory!
    heapInt = nullptr;           // Good practice: avoid dangling pointer
    
    // Allocate with initialization
    int* heapInt2 = new int(77);
    cout << "Initialized heap int: " << *heapInt2 << endl;
    delete heapInt2;
    heapInt2 = nullptr;
    
    // Allocate object
    string* heapString = new string("Hello, Heap!");
    cout << "Heap string: " << *heapString << endl;
    delete heapString;
    heapString = nullptr;
    cout << endl;
    
    // ============================================
    // 3. DYNAMIC ARRAY ALLOCATION (new[]/delete[])
    // ============================================
    cout << "=== Dynamic Arrays ===" << endl;
    
    int size = 5;
    int* arr = new int[size];    // Allocate array
    
    // Initialize array
    for (int i = 0; i < size; i++) {
        arr[i] = i * 10;
    }
    
    // Print array
    cout << "Array elements: ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
    
    delete[] arr;                // Use delete[] for arrays!
    arr = nullptr;
    cout << endl;
    
    // ============================================
    // 4. COMMON PITFALLS
    // ============================================
    cout << "=== Common Pitfalls ===" << endl;
    
    // Memory leak example (commented to avoid actual leak)
    // int* leak = new int(99);
    // leak = nullptr;  // MEMORY LEAK! Should delete first
    
    // Dangling pointer example
    int* dangling = new int(123);
    delete dangling;
    // *dangling = 456;  // DANGEROUS! Undefined behavior
    dangling = nullptr;  // Fix: set to nullptr after delete
    
    // Double delete example
    // delete dangling;  // CRASH! Already deleted
    // Solution: setting to nullptr prevents this
    delete dangling;     // Safe: deleting nullptr does nothing
    
    cout << "Pitfall examples shown (commented)" << endl << endl;
    
    // ============================================
    // 5. POINTER ARITHMETIC
    // ============================================
    cout << "=== Pointer Arithmetic ===" << endl;
    
    int* numbers = new int[5]{10, 20, 30, 40, 50};
    
    cout << "Using pointer arithmetic:" << endl;
    for (int i = 0; i < 5; i++) {
        cout << "*(numbers + " << i << ") = " << *(numbers + i) << endl;
    }
    
    delete[] numbers;
    numbers = nullptr;
    cout << endl;
    
    // ============================================
    // 6. NULL vs nullptr
    // ============================================
    cout << "=== nullptr vs NULL ===" << endl;
    
    int* ptr1 = nullptr;  // Modern C++ (C++11+)
    int* ptr2 = NULL;     // Old C style
    int* ptr3 = 0;        // Also works but not recommended
    
    if (ptr1 == nullptr) {
        cout << "ptr1 is null (recommended in modern C++)" << endl;
    }
    cout << endl;
    
    // ============================================
    // 7. BEST PRACTICES
    // ============================================
    cout << "=== Best Practices Summary ===" << endl;
    cout << "1. Always delete what you new" << endl;
    cout << "2. Use delete[] for arrays allocated with new[]" << endl;
    cout << "3. Set pointers to nullptr after delete" << endl;
    cout << "4. Check for nullptr before dereferencing" << endl;
    cout << "5. Prefer smart pointers (unique_ptr, shared_ptr) in modern C++" << endl;
    cout << "6. Never dereference a deleted or null pointer" << endl;
    
    return 0;
}
