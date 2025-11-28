#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <utility>  // for std::move

using namespace std;

// Helper class to track lifecycle
class Resource {
private:
    string name;
    int* data;
public:
    Resource(const string& n) : name(n), data(new int(100)) {
        cout << "  [Constructor] Resource '" << name << "' created" << endl;
    }
    
    // Move constructor
    Resource(Resource&& other) noexcept : name(move(other.name)), data(other.data) {
        other.data = nullptr;
        cout << "  [Move Constructor] Resource '" << name << "' moved" << endl;
    }
    
    // Move assignment
    Resource& operator=(Resource&& other) noexcept {
        if (this != &other) {
            delete data;
            name = move(other.name);
            data = other.data;
            other.data = nullptr;
            cout << "  [Move Assignment] Resource '" << name << "' moved" << endl;
        }
        return *this;
    }
    
    // Disable copy to emphasize move
    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;
    
    ~Resource() {
        cout << "  [Destructor] Resource '" << name << "' destroyed" << endl;
        delete data;
    }
    
    void use() const {
        cout << "  Using resource: " << name;
        if (data) cout << " (data: " << *data << ")";
        cout << endl;
    }
    
    string getName() const { return name; }
};

// ============================================
// MOVE WITH UNIQUE_PTR
// ============================================
void moveUniquePtr() {
    cout << "=== std::move with unique_ptr ===" << endl;
    
    unique_ptr<Resource> ptr1 = make_unique<Resource>("UniqueRes1");
    cout << "ptr1 is " << (ptr1 ? "valid" : "null") << endl;
    
    // Transfer ownership using std::move
    unique_ptr<Resource> ptr2 = move(ptr1);
    cout << "\nAfter move(ptr1) to ptr2:" << endl;
    cout << "  ptr1 is " << (ptr1 ? "valid" : "null") << endl;
    cout << "  ptr2 is " << (ptr2 ? "valid" : "null") << endl;
    
    if (ptr2) {
        ptr2->use();
    }
    
    // Attempting to use ptr1 would be dangerous!
    // ptr1->use();  // CRASH! ptr1 is now null
    
    cout << "Exiting moveUniquePtr scope..." << endl;
}

void moveUniquePtrReassignment() {
    cout << "\n=== Reassigning unique_ptr with move ===" << endl;
    
    unique_ptr<Resource> ptr = make_unique<Resource>("First");
    ptr->use();
    
    cout << "\nReassigning ptr with a new resource:" << endl;
    // Old resource is automatically deleted before assignment
    ptr = make_unique<Resource>("Second");
    ptr->use();
    
    cout << "Exiting moveUniquePtrReassignment scope..." << endl;
}

unique_ptr<Resource> createResource(const string& name) {
    auto res = make_unique<Resource>(name);
    // Return value optimization (RVO) or move
    return res;  // std::move not needed here (actually harmful)
}

void moveUniquePtrFromFunction() {
    cout << "\n=== Returning unique_ptr from Function ===" << endl;
    
    // Ownership transferred from function to ptr
    unique_ptr<Resource> ptr = createResource("FunctionRes");
    ptr->use();
    
    cout << "Exiting moveUniquePtrFromFunction scope..." << endl;
}

void moveUniquePtrToFunction(unique_ptr<Resource> ptr) {
    cout << "  Inside moveUniquePtrToFunction:" << endl;
    if (ptr) {
        ptr->use();
    }
    // ptr is destroyed here
    cout << "  Exiting moveUniquePtrToFunction..." << endl;
}

void passingUniquePtrToFunction() {
    cout << "\n=== Passing unique_ptr to Function ===" << endl;
    
    auto ptr = make_unique<Resource>("PassedRes");
    cout << "Before passing to function:" << endl;
    cout << "  ptr is " << (ptr ? "valid" : "null") << endl;
    
    // Transfer ownership to function
    moveUniquePtrToFunction(move(ptr));
    
    cout << "After function call:" << endl;
    cout << "  ptr is " << (ptr ? "valid" : "null") << endl;
    
    cout << "Exiting passingUniquePtrToFunction scope..." << endl;
}

// ============================================
// MOVE WITH SHARED_PTR
// ============================================
void moveSharedPtr() {
    cout << "\n=== std::move with shared_ptr ===" << endl;
    
    shared_ptr<Resource> ptr1 = make_shared<Resource>("SharedRes1");
    cout << "ptr1 use_count: " << ptr1.use_count() << endl;
    
    // Move shared_ptr (transfers ownership without copying control block)
    shared_ptr<Resource> ptr2 = move(ptr1);
    cout << "\nAfter move(ptr1) to ptr2:" << endl;
    cout << "  ptr1 is " << (ptr1 ? "valid" : "null") << endl;
    cout << "  ptr1 use_count: " << ptr1.use_count() << endl;
    cout << "  ptr2 is " << (ptr2 ? "valid" : "null") << endl;
    cout << "  ptr2 use_count: " << ptr2.use_count() << endl;
    
    cout << "Exiting moveSharedPtr scope..." << endl;
}

void copyVsMoveSharedPtr() {
    cout << "\n=== Copy vs Move with shared_ptr ===" << endl;
    
    shared_ptr<Resource> original = make_shared<Resource>("SharedRes2");
    cout << "original use_count: " << original.use_count() << endl;
    
    // Copy: increases reference count
    shared_ptr<Resource> copied = original;
    cout << "\nAfter copy:" << endl;
    cout << "  original use_count: " << original.use_count() << endl;
    cout << "  copied use_count: " << copied.use_count() << endl;
    
    // Move: transfers ownership, no reference count increase
    shared_ptr<Resource> moved = move(original);
    cout << "\nAfter move:" << endl;
    cout << "  original is " << (original ? "valid" : "null") << endl;
    cout << "  copied use_count: " << copied.use_count() << endl;
    cout << "  moved use_count: " << moved.use_count() << endl;
    
    cout << "Exiting copyVsMoveSharedPtr scope..." << endl;
}

// ============================================
// MOVE IN CONTAINERS
// ============================================
void moveInVectors() {
    cout << "\n=== Moving unique_ptrs in Vectors ===" << endl;
    
    vector<unique_ptr<Resource>> resources;
    
    // Must use move to add unique_ptr to vector
    auto res1 = make_unique<Resource>("VecRes1");
    resources.push_back(move(res1));
    cout << "res1 is now " << (res1 ? "valid" : "null") << endl;
    
    // Or create directly in the vector
    resources.push_back(make_unique<Resource>("VecRes2"));
    resources.push_back(make_unique<Resource>("VecRes3"));
    
    cout << "\nVector contains " << resources.size() << " resources" << endl;
    
    // Move element out of vector
    unique_ptr<Resource> extracted = move(resources[0]);
    cout << "\nExtracted resource from vector:" << endl;
    if (extracted) {
        extracted->use();
    }
    // resources[0] is now null but still in vector
    cout << "resources[0] is " << (resources[0] ? "valid" : "null") << endl;
    
    cout << "Exiting moveInVectors scope..." << endl;
}

// ============================================
// MOVE SEMANTICS WITH RAW OBJECTS
// ============================================
void moveRawObjects() {
    cout << "\n=== std::move with Raw Objects ===" << endl;
    
    Resource res1("RawRes1");
    res1.use();
    
    cout << "\nMoving res1 to res2:" << endl;
    Resource res2 = move(res1);
    res2.use();
    
    // res1 is in valid but unspecified state after move
    cout << "res1 after move: " << res1.getName() << " (moved-from state)" << endl;
    
    cout << "Exiting moveRawObjects scope..." << endl;
}

// ============================================
// COMMON PITFALLS
// ============================================
void commonPitfalls() {
    cout << "\n=== Common Pitfalls with std::move ===" << endl;
    
    cout << "\n1. Using after move:" << endl;
    unique_ptr<Resource> ptr1 = make_unique<Resource>("Pitfall1");
    unique_ptr<Resource> ptr2 = move(ptr1);
    // ptr1->use();  // CRASH! Don't use after move
    if (!ptr1) {
        cout << "  ptr1 is null after move (correct check)" << endl;
    }
    
    cout << "\n2. Moving from const (won't compile):" << endl;
    const unique_ptr<Resource> constPtr = make_unique<Resource>("Const");
    // auto moved = move(constPtr);  // ERROR! Can't move from const
    cout << "  Cannot move from const unique_ptr (commented out)" << endl;
    
    cout << "\n3. Unnecessary move on return:" << endl;
    cout << "  Don't use std::move on return - it prevents RVO" << endl;
    cout << "  return res;     // Good - allows RVO" << endl;
    cout << "  return move(res);  // Bad - forces move, prevents RVO" << endl;
    
    cout << "\n4. Moving shared_ptr when copy is intended:" << endl;
    shared_ptr<Resource> shared1 = make_shared<Resource>("Shared");
    cout << "  shared1 use_count: " << shared1.use_count() << endl;
    // If you want to share, copy don't move!
    shared_ptr<Resource> shared2 = shared1;  // Copy (good for sharing)
    cout << "  After copy, use_count: " << shared1.use_count() << endl;
    // shared_ptr<Resource> shared3 = move(shared1);  // Move (loses original)
    
    cout << "Exiting commonPitfalls scope..." << endl;
}

// ============================================
// BEST PRACTICES
// ============================================
void bestPractices() {
    cout << "\n=== Best Practices for std::move ===" << endl;
    
    cout << "\n1. Moving unique_ptr:" << endl;
    cout << "   - REQUIRED to transfer ownership" << endl;
    cout << "   - Use when passing to functions (pass by value)" << endl;
    cout << "   - Use when storing in containers" << endl;
    
    cout << "\n2. Moving shared_ptr:" << endl;
    cout << "   - Optional performance optimization" << endl;
    cout << "   - Use when you don't need the source anymore" << endl;
    cout << "   - Avoids atomic reference count increment/decrement" << endl;
    
    cout << "\n3. General rules:" << endl;
    cout << "   - Don't use moved-from objects (except to reassign)" << endl;
    cout << "   - Don't std::move const objects" << endl;
    cout << "   - Don't std::move return values (blocks RVO)" << endl;
    cout << "   - Do move when transferring unique ownership" << endl;
    cout << "   - Do move expensive-to-copy objects when appropriate" << endl;
    
    cout << "\n4. Check after move:" << endl;
    cout << "   - unique_ptr: check if(ptr) before use" << endl;
    cout << "   - shared_ptr: check if(ptr) or use_count()" << endl;
    cout << "   - Raw objects: depends on object's move semantics" << endl;
}

// ============================================
// MAIN
// ============================================
int main() {
    cout << "========================================" << endl;
    cout << "STD::MOVE WITH SMART POINTERS" << endl;
    cout << "========================================" << endl;
    
    moveUniquePtr();
    moveUniquePtrReassignment();
    moveUniquePtrFromFunction();
    passingUniquePtrToFunction();
    
    moveSharedPtr();
    copyVsMoveSharedPtr();
    
    moveInVectors();
    moveRawObjects();
    
    commonPitfalls();
    bestPractices();
    
    cout << "\n========================================" << endl;
    cout << "Program ending" << endl;
    cout << "========================================" << endl;
    
    return 0;
}
