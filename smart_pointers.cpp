#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace std;

// Helper class to demonstrate object lifecycle
class Resource {
private:
    string name;
public:
    Resource(const string& n) : name(n) {
        cout << "  [Constructor] Resource '" << name << "' created" << endl;
    }
    
    ~Resource() {
        cout << "  [Destructor] Resource '" << name << "' destroyed" << endl;
    }
    
    void use() const {
        cout << "  Using resource: " << name << endl;
    }
    
    string getName() const { return name; }
};

// ============================================
// UNIQUE_PTR EXAMPLES
// ============================================
void uniquePtrBasics() {
    cout << "=== unique_ptr Basics ===" << endl;
    
    // Create unique_ptr
    unique_ptr<Resource> ptr1(new Resource("Unique1"));
    ptr1->use();
    
    // Better: use make_unique (C++14)
    auto ptr2 = make_unique<Resource>("Unique2");
    ptr2->use();
    
    // Automatic cleanup when scope ends
    cout << "Exiting uniquePtrBasics scope..." << endl;
}

void uniquePtrOwnership() {
    cout << "\n=== unique_ptr Ownership Transfer ===" << endl;
    
    unique_ptr<Resource> ptr1 = make_unique<Resource>("Movable");
    cout << "ptr1 owns resource: " << (ptr1 ? "yes" : "no") << endl;
    
    // Transfer ownership with move
    unique_ptr<Resource> ptr2 = move(ptr1);
    cout << "After move:" << endl;
    cout << "  ptr1 owns resource: " << (ptr1 ? "yes" : "no") << endl;
    cout << "  ptr2 owns resource: " << (ptr2 ? "yes" : "no") << endl;
    
    // Cannot copy unique_ptr (compilation error if uncommented)
    // unique_ptr<Resource> ptr3 = ptr2;  // ERROR!
    
    cout << "Exiting uniquePtrOwnership scope..." << endl;
}

void uniquePtrArrays() {
    cout << "\n=== unique_ptr with Arrays ===" << endl;
    
    // Array of integers
    unique_ptr<int[]> arr = make_unique<int[]>(5);
    
    for (int i = 0; i < 5; i++) {
        arr[i] = i * 10;
    }
    
    cout << "Array elements: ";
    for (int i = 0; i < 5; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
    
    // Automatic cleanup with delete[]
    cout << "Exiting uniquePtrArrays scope..." << endl;
}

// ============================================
// SHARED_PTR EXAMPLES
// ============================================
void sharedPtrBasics() {
    cout << "\n=== shared_ptr Basics ===" << endl;
    
    shared_ptr<Resource> ptr1 = make_shared<Resource>("Shared1");
    cout << "ptr1 use_count: " << ptr1.use_count() << endl;
    
    {
        // Create another shared_ptr sharing ownership
        shared_ptr<Resource> ptr2 = ptr1;
        cout << "After creating ptr2:" << endl;
        cout << "  ptr1 use_count: " << ptr1.use_count() << endl;
        cout << "  ptr2 use_count: " << ptr2.use_count() << endl;
        
        shared_ptr<Resource> ptr3 = ptr1;
        cout << "After creating ptr3:" << endl;
        cout << "  ptr1 use_count: " << ptr1.use_count() << endl;
        
        cout << "Exiting inner scope..." << endl;
    }
    
    cout << "After inner scope (ptr2 and ptr3 destroyed):" << endl;
    cout << "  ptr1 use_count: " << ptr1.use_count() << endl;
    
    cout << "Exiting sharedPtrBasics scope..." << endl;
}

void sharedPtrInContainers() {
    cout << "\n=== shared_ptr in Containers ===" << endl;
    
    vector<shared_ptr<Resource>> resources;
    
    // Add shared resources to vector
    resources.push_back(make_shared<Resource>("VecItem1"));
    resources.push_back(make_shared<Resource>("VecItem2"));
    resources.push_back(make_shared<Resource>("VecItem3"));
    
    cout << "Resources in vector:" << endl;
    for (const auto& res : resources) {
        cout << "  " << res->getName() << " (use_count: " << res.use_count() << ")" << endl;
    }
    
    // Copy a shared_ptr
    shared_ptr<Resource> external = resources[0];
    cout << "After creating external copy of first resource:" << endl;
    cout << "  use_count: " << resources[0].use_count() << endl;
    
    cout << "Exiting sharedPtrInContainers scope..." << endl;
}

// ============================================
// WEAK_PTR EXAMPLES
// ============================================
void weakPtrBasics() {
    cout << "\n=== weak_ptr Basics ===" << endl;
    
    weak_ptr<Resource> weakPtr;
    
    {
        shared_ptr<Resource> sharedPtr = make_shared<Resource>("Weak1");
        weakPtr = sharedPtr;  // weak_ptr doesn't increase reference count
        
        cout << "Inside inner scope:" << endl;
        cout << "  shared_ptr use_count: " << sharedPtr.use_count() << endl;
        cout << "  weak_ptr expired: " << (weakPtr.expired() ? "yes" : "no") << endl;
        
        // Convert weak_ptr to shared_ptr to use it
        if (auto locked = weakPtr.lock()) {
            cout << "  Successfully locked weak_ptr" << endl;
            locked->use();
            cout << "  use_count during lock: " << locked.use_count() << endl;
        }
        
        cout << "Exiting inner scope..." << endl;
    }
    
    cout << "After inner scope (shared_ptr destroyed):" << endl;
    cout << "  weak_ptr expired: " << (weakPtr.expired() ? "yes" : "no") << endl;
    
    // Attempting to lock expired weak_ptr returns nullptr
    if (auto locked = weakPtr.lock()) {
        cout << "  Locked successfully (shouldn't happen)" << endl;
    } else {
        cout << "  Cannot lock expired weak_ptr" << endl;
    }
}

// Circular reference problem demonstration
class Node {
public:
    string name;
    shared_ptr<Node> next;  // This can cause memory leak if circular
    weak_ptr<Node> prev;    // weak_ptr breaks the cycle
    
    Node(const string& n) : name(n) {
        cout << "  [Constructor] Node '" << name << "' created" << endl;
    }
    
    ~Node() {
        cout << "  [Destructor] Node '" << name << "' destroyed" << endl;
    }
};

void weakPtrCircularReference() {
    cout << "\n=== weak_ptr Breaking Circular References ===" << endl;
    
    auto node1 = make_shared<Node>("Node1");
    auto node2 = make_shared<Node>("Node2");
    
    // Create bidirectional link (next uses shared_ptr, prev uses weak_ptr)
    node1->next = node2;
    node2->prev = node1;  // weak_ptr doesn't increase reference count
    
    cout << "node1 use_count: " << node1.use_count() << endl;
    cout << "node2 use_count: " << node2.use_count() << endl;
    
    // Access prev through weak_ptr
    if (auto prevNode = node2->prev.lock()) {
        cout << "node2's previous node: " << prevNode->name << endl;
    }
    
    cout << "Exiting weakPtrCircularReference scope..." << endl;
    // Both nodes will be properly destroyed (no memory leak)
}

// ============================================
// COMPARISON AND BEST PRACTICES
// ============================================
void bestPractices() {
    cout << "\n=== Best Practices Summary ===" << endl;
    
    cout << "\nunique_ptr:" << endl;
    cout << "  - Use for exclusive ownership" << endl;
    cout << "  - Cannot be copied, only moved" << endl;
    cout << "  - Zero overhead compared to raw pointers" << endl;
    cout << "  - Default choice for ownership" << endl;
    
    cout << "\nshared_ptr:" << endl;
    cout << "  - Use for shared ownership" << endl;
    cout << "  - Reference counted (small overhead)" << endl;
    cout << "  - Automatically deleted when last owner dies" << endl;
    cout << "  - Thread-safe reference counting" << endl;
    
    cout << "\nweak_ptr:" << endl;
    cout << "  - Use to observe without owning" << endl;
    cout << "  - Breaks circular references" << endl;
    cout << "  - Must lock() before use" << endl;
    cout << "  - Check expired() to see if resource still exists" << endl;
    
    cout << "\nGeneral Rules:" << endl;
    cout << "  1. Prefer make_unique/make_shared over new" << endl;
    cout << "  2. Use unique_ptr by default" << endl;
    cout << "  3. Use shared_ptr only when truly needed" << endl;
    cout << "  4. Use weak_ptr for caches and observers" << endl;
    cout << "  5. Never mix smart pointers and raw pointers" << endl;
}

// ============================================
// MAIN
// ============================================
int main() {
    cout << "========================================" << endl;
    cout << "SMART POINTERS DEMONSTRATION" << endl;
    cout << "========================================" << endl;
    
    uniquePtrBasics();
    uniquePtrOwnership();
    uniquePtrArrays();
    
    sharedPtrBasics();
    sharedPtrInContainers();
    
    weakPtrBasics();
    weakPtrCircularReference();
    
    bestPractices();
    
    cout << "\n========================================" << endl;
    cout << "Program ending - all smart pointers cleaned up automatically" << endl;
    cout << "========================================" << endl;
    
    return 0;
}
