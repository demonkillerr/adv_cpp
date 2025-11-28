#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <memory>
#include <utility>
#include <functional>

using namespace std;

// ============================================
// BASIC AUTO USAGE
// ============================================
void autoBasics() {
    cout << "=== Basic auto Usage ===" << endl;
    
    // Type deduction for simple types
    auto i = 42;              // int
    auto d = 3.14;            // double
    auto f = 3.14f;           // float
    auto c = 'x';             // char
    auto b = true;            // bool
    auto str = "Hello";       // const char*
    auto s = string("World"); // std::string
    
    cout << "i (int): " << i << endl;
    cout << "d (double): " << d << endl;
    cout << "f (float): " << f << endl;
    cout << "c (char): " << c << endl;
    cout << "b (bool): " << b << endl;
    cout << "str (const char*): " << str << endl;
    cout << "s (string): " << s << endl;
    cout << endl;
}

// ============================================
// AUTO WITH POINTERS AND REFERENCES
// ============================================
void autoWithPointersAndRefs() {
    cout << "=== auto with Pointers and References ===" << endl;
    
    int value = 100;
    int* ptr = &value;
    int& ref = value;
    
    // auto drops references!
    auto a1 = ref;        // int (not int&)
    a1 = 200;             // Doesn't change 'value'
    cout << "value after a1 = 200: " << value << endl;
    
    // Use auto& to preserve reference
    auto& a2 = ref;       // int&
    a2 = 300;             // Changes 'value'
    cout << "value after a2 = 300: " << value << endl;
    
    // auto with pointers
    auto a3 = ptr;        // int*
    *a3 = 400;            // Changes 'value'
    cout << "value after *a3 = 400: " << value << endl;
    
    // const and auto
    const int constVal = 500;
    auto a4 = constVal;         // int (drops const!)
    const auto a5 = constVal;   // const int (explicit const)
    auto& a6 = constVal;        // const int& (preserves const)
    
    cout << endl;
}

// ============================================
// AUTO WITH ITERATORS
// ============================================
void autoWithIterators() {
    cout << "=== auto with Iterators ===" << endl;
    
    vector<int> vec = {1, 2, 3, 4, 5};
    
    // Without auto (verbose!)
    cout << "Without auto: ";
    for (vector<int>::iterator it = vec.begin(); it != vec.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;
    
    // With auto (clean!)
    cout << "With auto: ";
    for (auto it = vec.begin(); it != vec.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;
    
    // Range-based for with auto
    cout << "Range-based for: ";
    for (auto value : vec) {  // Copy
        cout << value << " ";
    }
    cout << endl;
    
    // Range-based for with auto& (avoid copy)
    cout << "Modifying with auto&: ";
    for (auto& value : vec) {
        value *= 2;
    }
    for (auto value : vec) {
        cout << value << " ";
    }
    cout << endl;
    
    // Range-based for with const auto& (read-only, no copy)
    cout << "Read-only with const auto&: ";
    for (const auto& value : vec) {
        cout << value << " ";
    }
    cout << endl << endl;
}

// ============================================
// AUTO WITH COMPLEX TYPES
// ============================================
void autoWithComplexTypes() {
    cout << "=== auto with Complex Types ===" << endl;
    
    // Map with complex types
    map<string, vector<int>> data;
    data["first"] = {1, 2, 3};
    data["second"] = {4, 5, 6};
    
    // Without auto (painful!)
    cout << "Without auto:" << endl;
    for (map<string, vector<int>>::iterator it = data.begin(); 
         it != data.end(); ++it) {
        cout << "  " << it->first << ": ";
        for (vector<int>::iterator vit = it->second.begin(); 
             vit != it->second.end(); ++vit) {
            cout << *vit << " ";
        }
        cout << endl;
    }
    
    // With auto (much better!)
    cout << "With auto:" << endl;
    for (auto& pair : data) {
        cout << "  " << pair.first << ": ";
        for (auto value : pair.second) {
            cout << value << " ";
        }
        cout << endl;
    }
    
    // Structured bindings (C++17) with auto
    cout << "With structured bindings (C++17):" << endl;
    for (const auto& [key, values] : data) {
        cout << "  " << key << ": ";
        for (auto value : values) {
            cout << value << " ";
        }
        cout << endl;
    }
    cout << endl;
}

// ============================================
// AUTO WITH SMART POINTERS
// ============================================
void autoWithSmartPointers() {
    cout << "=== auto with Smart Pointers ===" << endl;
    
    // unique_ptr
    auto ptr1 = make_unique<int>(42);
    cout << "unique_ptr value: " << *ptr1 << endl;
    
    // shared_ptr
    auto ptr2 = make_shared<string>("Smart pointer");
    cout << "shared_ptr value: " << *ptr2 << endl;
    
    // Vector of unique_ptr
    vector<unique_ptr<int>> vec;
    vec.push_back(make_unique<int>(10));
    vec.push_back(make_unique<int>(20));
    
    cout << "Vector of unique_ptr: ";
    for (const auto& ptr : vec) {  // const auto& to avoid move
        cout << *ptr << " ";
    }
    cout << endl << endl;
}

// ============================================
// AUTO WITH FUNCTIONS AND LAMBDAS
// ============================================
int regularFunction(int x) {
    return x * 2;
}

void autoWithFunctionsAndLambdas() {
    cout << "=== auto with Functions and Lambdas ===" << endl;
    
    // Lambda with auto
    auto lambda1 = [](int x) { return x * 2; };
    cout << "lambda1(5): " << lambda1(5) << endl;
    
    // Lambda with capture
    int multiplier = 3;
    auto lambda2 = [multiplier](int x) { return x * multiplier; };
    cout << "lambda2(5): " << lambda2(5) << endl;
    
    // Generic lambda (C++14)
    auto lambda3 = [](auto x, auto y) { return x + y; };
    cout << "lambda3(10, 20): " << lambda3(10, 20) << endl;
    cout << "lambda3(1.5, 2.5): " << lambda3(1.5, 2.5) << endl;
    
    // Function pointer with auto
    auto funcPtr = &regularFunction;
    cout << "funcPtr(7): " << funcPtr(7) << endl;
    
    // std::function with auto
    auto func = function<int(int)>(regularFunction);
    cout << "func(8): " << func(8) << endl;
    cout << endl;
}

// ============================================
// AUTO RETURN TYPE (C++14)
// ============================================
auto add(int a, int b) {
    return a + b;  // Return type deduced as int
}

auto createVector() {
    return vector<int>{1, 2, 3, 4, 5};
}

// Trailing return type (C++11)
auto multiply(int a, int b) -> int {
    return a * b;
}

void autoReturnTypes() {
    cout << "=== auto Return Types ===" << endl;
    
    auto result1 = add(10, 20);
    cout << "add(10, 20): " << result1 << endl;
    
    auto vec = createVector();
    cout << "createVector(): ";
    for (auto v : vec) {
        cout << v << " ";
    }
    cout << endl;
    
    auto result2 = multiply(6, 7);
    cout << "multiply(6, 7): " << result2 << endl;
    cout << endl;
}

// ============================================
// DECLTYPE VS AUTO
// ============================================
void decltypeVsAuto() {
    cout << "=== decltype vs auto ===" << endl;
    
    int x = 42;
    int& ref = x;
    
    // auto drops reference
    auto a1 = ref;     // int
    a1 = 100;
    cout << "x after auto a1 = ref; a1 = 100: " << x << endl;
    
    // decltype preserves exact type
    decltype(ref) d1 = x;  // int&
    d1 = 200;
    cout << "x after decltype(ref) d1 = x; d1 = 200: " << x << endl;
    
    // decltype(auto) - deduces type including references (C++14)
    decltype(auto) d2 = ref;  // int&
    d2 = 300;
    cout << "x after decltype(auto) d2 = ref; d2 = 300: " << x << endl;
    cout << endl;
}

// ============================================
// WHEN NOT TO USE AUTO
// ============================================
void whenNotToUseAuto() {
    cout << "=== When NOT to Use auto ===" << endl;
    
    cout << "\n1. When type is not obvious:" << endl;
    auto result = someComplexCalculation();  // What type is this?
    // Better: int result = someComplexCalculation();
    cout << "   Prefer explicit types when clarity is important" << endl;
    
    cout << "\n2. When you need a specific type:" << endl;
    auto val1 = 5 / 2;      // int (2)
    double val2 = 5 / 2.0;  // double (2.5)
    cout << "   auto val1 = 5 / 2: " << val1 << endl;
    cout << "   double val2 = 5 / 2.0: " << val2 << endl;
    
    cout << "\n3. When proxy types are involved:" << endl;
    vector<bool> bools = {true, false, true};
    // auto b = bools[0];  // Proxy type, not bool!
    bool b = bools[0];     // Correct
    cout << "   vector<bool> returns proxy, not bool&" << endl;
    
    cout << endl;
}

int someComplexCalculation() {
    return 42;
}

// ============================================
// BEST PRACTICES
// ============================================
void bestPractices() {
    cout << "=== Best Practices for auto ===" << endl;
    
    cout << "\nWHEN TO USE auto:" << endl;
    cout << "  1. Iterator types (vector<int>::iterator)" << endl;
    cout << "  2. Complex template types" << endl;
    cout << "  3. Lambda expressions" << endl;
    cout << "  4. Type is obvious from context (make_unique, make_shared)" << endl;
    cout << "  5. Range-based for loops" << endl;
    cout << "  6. Avoiding type name repetition" << endl;
    
    cout << "\nWHEN NOT TO USE auto:" << endl;
    cout << "  1. Type is not clear from initialization" << endl;
    cout << "  2. You need implicit conversions" << endl;
    cout << "  3. Working with proxy types (vector<bool>)" << endl;
    cout << "  4. API documentation or teaching code" << endl;
    
    cout << "\nCOMMON PATTERNS:" << endl;
    cout << "  auto value       - Copy" << endl;
    cout << "  auto& value      - Reference (can modify)" << endl;
    cout << "  const auto& value - Const reference (read-only, no copy)" << endl;
    cout << "  auto&& value     - Universal/forwarding reference" << endl;
    cout << "  auto* ptr        - Explicit pointer (optional, auto works)" << endl;
}

// ============================================
// MAIN
// ============================================
int main() {
    cout << "========================================" << endl;
    cout << "AUTO KEYWORD DEMONSTRATION" << endl;
    cout << "========================================" << endl;
    
    autoBasics();
    autoWithPointersAndRefs();
    autoWithIterators();
    autoWithComplexTypes();
    autoWithSmartPointers();
    autoWithFunctionsAndLambdas();
    autoReturnTypes();
    decltypeVsAuto();
    whenNotToUseAuto();
    bestPractices();
    
    cout << "========================================" << endl;
    cout << "Program ending" << endl;
    cout << "========================================" << endl;
    
    return 0;
}
