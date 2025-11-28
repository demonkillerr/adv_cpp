# C++ Memory Management and Modern Features

This repository contains educational examples demonstrating C++ memory management concepts, smart pointers, move semantics, and the `auto` keyword.

## 📚 Programs Overview

### 1. pointers.cpp
Demonstrates **raw C++ pointers** with manual memory management using `new` and `delete`.

**Topics covered:**
- Basic pointer concepts and dereferencing
- Dynamic memory allocation with `new` and `delete`
- Dynamic array allocation with `new[]` and `delete[]`
- Common pitfalls (memory leaks, dangling pointers, double deletion)
- Pointer arithmetic
- `nullptr` vs `NULL`
- Best practices for raw pointer management

### 2. smart_pointers.cpp
Demonstrates **modern C++ smart pointers** that provide automatic memory management.

**Topics covered:**
- `std::unique_ptr` - Exclusive ownership
- `std::shared_ptr` - Shared ownership with reference counting
- `std::weak_ptr` - Non-owning references to break circular dependencies
- Using `make_unique` and `make_shared`
- Smart pointers in containers
- Breaking circular references with `weak_ptr`
- Comparing different smart pointer types

### 3. std_move.cpp
Demonstrates **std::move** and move semantics for efficient ownership transfer.

**Topics covered:**
- Moving `unique_ptr` (required for ownership transfer)
- Moving `shared_ptr` (optimization)
- Passing smart pointers to functions
- Returning smart pointers from functions
- Moving objects in containers
- Move semantics with raw objects
- Common pitfalls (using after move, unnecessary moves)
- Best practices for `std::move`

### 4. auto.cpp
Demonstrates the **auto keyword** for type deduction in modern C++.

**Topics covered:**
- Basic `auto` usage with simple types
- `auto` with pointers and references
- `auto` with iterators (simplifying code)
- `auto` with complex types (maps, nested containers)
- `auto` with smart pointers
- `auto` with lambdas and function pointers
- `auto` return types (C++14)
- Structured bindings with `auto` (C++17)
- `decltype` vs `auto` vs `decltype(auto)`
- When NOT to use `auto`
- Best practices

## 🔨 Makefile Commands

### Building Programs

```bash
# Build all programs
make

# Build individual programs
make pointers
make smart_pointers
make std_move
make auto

# Build with debug symbols (no optimization)
make debug                 # Build all with debug info
make debug-pointers        # Debug build for pointers
make debug-smart           # Debug build for smart_pointers
make debug-move            # Debug build for std_move
make debug-auto            # Debug build for auto
```

### Running Programs

```bash
# Run individual programs
make run-pointers          # Compile and run pointers
make run-smart             # Compile and run smart_pointers
make run-move              # Compile and run std_move
make run-auto              # Compile and run auto

# Run all programs in sequence
make run-all               # Compile and run all programs
```

### Cleaning

```bash
# Remove all compiled executables
make clean
```

### Direct Execution

After building, you can also run programs directly:
```bash
./pointers
./smart_pointers
./std_move
./auto
```

## 📖 Concept Guide

### Raw Pointers vs Smart Pointers

| Feature | Raw Pointers | Smart Pointers |
|---------|--------------|----------------|
| Memory Management | Manual (`new`/`delete`) | Automatic (RAII) |
| Ownership | Unclear | Clear and explicit |
| Memory Leaks | Possible | Prevented |
| Exception Safety | Requires care | Built-in |
| Overhead | None | Minimal (unique_ptr: 0, shared_ptr: small) |
| Modern C++ | Legacy | Recommended |

### RAII (Resource Acquisition Is Initialization)

**RAII** is one of the most important idioms in C++ and the foundation of modern C++ resource management.

#### What is RAII?

RAII is a programming technique where:
1. **Resource acquisition happens in the constructor** - When an object is created, it acquires the resource
2. **Resource release happens in the destructor** - When the object is destroyed, it automatically releases the resource
3. **Object lifetime controls resource lifetime** - The resource lives exactly as long as the object

#### Why RAII Matters

**Problems RAII solves:**
- ✅ **Memory leaks** - Resources are always cleaned up, even if exceptions occur
- ✅ **Exception safety** - Stack unwinding automatically calls destructors
- ✅ **Resource leaks** - Not just memory: files, locks, sockets, database connections
- ✅ **Forgetting to release** - Compiler guarantees cleanup
- ✅ **Double deletion** - Resources are owned by exactly one RAII object

**Without RAII (C-style):**
```cpp
// BAD: Manual resource management
void processFile() {
    FILE* file = fopen("data.txt", "r");
    if (!file) return;
    
    // ... do work ...
    
    if (error_condition) {
        // OOPS! Forgot to close file - RESOURCE LEAK
        return;
    }
    
    // ... more work ...
    
    fclose(file);  // Easy to forget or miss in error paths
}
```

**With RAII (C++-style):**
```cpp
// GOOD: RAII automatically manages resources
void processFile() {
    std::ifstream file("data.txt");
    if (!file) return;
    
    // ... do work ...
    
    if (error_condition) {
        return;  // File automatically closed by destructor
    }
    
    // ... more work ...
    
    // File automatically closed when 'file' goes out of scope
}
```

#### RAII in Smart Pointers

Smart pointers are the primary example of RAII in modern C++:

```cpp
void example() {
    // Constructor acquires memory
    std::unique_ptr<Widget> ptr = std::make_unique<Widget>();
    
    ptr->doSomething();
    
    if (someCondition) {
        throw std::runtime_error("Error!");
        // Even with exception, destructor runs and memory is freed
    }
    
    // Destructor automatically called, memory freed
}
```

**What happens:**
1. `make_unique` allocates memory and constructs the Widget
2. `unique_ptr` constructor takes ownership
3. When `ptr` goes out of scope (normal exit or exception), its destructor runs
4. `unique_ptr` destructor calls `delete` on the managed pointer
5. Memory is guaranteed to be freed - no leaks possible

#### RAII Beyond Memory

RAII applies to **all resources**, not just memory:

**File handles:**
```cpp
{
    std::ofstream file("output.txt");
    file << "Data";
    // File automatically closed and flushed
}
```

**Mutex locks:**
```cpp
void threadSafeOperation() {
    std::lock_guard<std::mutex> lock(myMutex);
    // Mutex locked
    
    // ... critical section ...
    
    // Mutex automatically unlocked, even if exception thrown
}
```

**Database connections:**
```cpp
{
    DatabaseConnection conn("server", "db");
    conn.execute("SELECT * FROM users");
    // Connection automatically closed
}
```

**Network sockets:**
```cpp
{
    Socket sock("192.168.1.1", 8080);
    sock.send(data);
    // Socket automatically closed
}
```

#### Creating Your Own RAII Classes

**Example: File lock**
```cpp
class FileLock {
private:
    int fd;
public:
    // Constructor acquires resource
    FileLock(const std::string& filename) {
        fd = open(filename.c_str(), O_RDWR);
        if (fd == -1) throw std::runtime_error("Cannot open file");
        flock(fd, LOCK_EX);  // Acquire exclusive lock
    }
    
    // Destructor releases resource
    ~FileLock() {
        if (fd != -1) {
            flock(fd, LOCK_UN);  // Release lock
            close(fd);           // Close file
        }
    }
    
    // Prevent copying (only one owner)
    FileLock(const FileLock&) = delete;
    FileLock& operator=(const FileLock&) = delete;
    
    // Allow moving
    FileLock(FileLock&& other) noexcept : fd(other.fd) {
        other.fd = -1;
    }
};

// Usage:
void processWithLock() {
    FileLock lock("data.txt");  // Automatically locked
    // ... work with file ...
    // Automatically unlocked when leaving scope
}
```

#### RAII Guarantees

**The RAII guarantee:**
> If an object is successfully constructed, its destructor **will** be called when it goes out of scope, no matter how the scope is exited (return, exception, etc.)

**This means:**
- ✅ Normal function return - destructor called
- ✅ Early return - destructor called
- ✅ Exception thrown - destructor called (stack unwinding)
- ✅ Going out of scope - destructor called
- ❌ Only NOT called if: program crashes, `std::terminate()`, or `exit()` called

#### RAII vs Manual Resource Management

| Aspect | Manual Management | RAII |
|--------|-------------------|------|
| Cleanup | Must remember to call | Automatic |
| Exception Safety | Must use try/catch/finally | Built-in |
| Error Prone | Very (easy to forget) | No (compiler enforced) |
| Code Complexity | High (many cleanup paths) | Low (one place: destructor) |
| Maintainability | Poor (cleanup scattered) | Excellent (encapsulated) |

#### RAII Best Practices

1. **One resource per RAII object** - Don't manage multiple unrelated resources in one class
2. **Acquire in constructor, release in destructor** - The core principle
3. **Make non-copyable by default** - Use `= delete` for copy operations
4. **Provide move semantics** - Allow efficient transfer of ownership
5. **Don't throw in destructors** - Mark destructors `noexcept`
6. **Use standard RAII types when possible** - `unique_ptr`, `shared_ptr`, `lock_guard`, etc.

#### Common RAII Types in Standard Library

```cpp
// Memory management
std::unique_ptr<T>        // Exclusive ownership
std::shared_ptr<T>        // Shared ownership
std::make_unique<T>()     // Create unique_ptr
std::make_shared<T>()     // Create shared_ptr

// File I/O
std::ifstream             // Input file (auto-closes)
std::ofstream             // Output file (auto-closes)
std::fstream              // File stream (auto-closes)

// Threading
std::lock_guard<Mutex>    // Lock mutex (auto-unlocks)
std::unique_lock<Mutex>   // Flexible lock (auto-unlocks)
std::scoped_lock<Mutexes...> // Lock multiple mutexes (C++17)

// Containers (manage their own memory)
std::vector<T>            // Dynamic array
std::string               // Dynamic string
std::map<K,V>             // Associative container
```

#### RAII and Exception Safety

RAII provides **strong exception safety guarantee**:

```cpp
void transferMoney(Account& from, Account& to, double amount) {
    // Without RAII: If exception occurs after withdrawal but before
    // deposit, money is lost!
    
    // With RAII: Use RAII transaction object
    Transaction trans;
    trans.withdraw(from, amount);    // Recorded in transaction
    trans.deposit(to, amount);       // Recorded in transaction
    trans.commit();                  // If this succeeds, changes applied
    
    // If exception before commit(), destructor rolls back
}
```

### Smart Pointer Comparison

| Type | Ownership | Copying | Moving | Use Case |
|------|-----------|---------|--------|----------|
| `unique_ptr` | Exclusive | ❌ No | ✅ Yes | Single owner, default choice |
| `shared_ptr` | Shared | ✅ Yes | ✅ Yes | Multiple owners needed |
| `weak_ptr` | None (observer) | ✅ Yes | ✅ Yes | Break cycles, non-owning reference |

### When to Use Each Smart Pointer

**Use `unique_ptr` when:**
- You have exclusive ownership
- Only one part of code should own the resource
- You need zero overhead
- **This should be your default choice**

**Use `shared_ptr` when:**
- Multiple parts of code need to share ownership
- Lifetime is managed by reference counting
- You need thread-safe reference counting
- Object should live until all owners are done

**Use `weak_ptr` when:**
- You need to observe without owning
- Breaking circular references (parent-child relationships)
- Implementing caches
- Observer pattern implementations

### std::move Best Practices

**DO use `std::move` when:**
- Transferring `unique_ptr` ownership (required)
- Optimizing `shared_ptr` transfer when source is no longer needed
- Moving expensive-to-copy objects
- Storing move-only types in containers

**DON'T use `std::move` when:**
- Returning local variables (prevents RVO/NRVO)
- Moving from `const` objects (won't compile)
- You'll need the source object again
- Copying is cheap (int, pointer, etc.)

### auto Keyword Guidelines

**Use `auto` for:**
```cpp
auto it = vec.begin();                    // Iterators
auto ptr = make_unique<Widget>();         // Smart pointers
auto lambda = [](int x) { return x*2; };  // Lambdas
for (const auto& item : container) {}     // Range-based for loops
auto result = some_complex_function();    // Complex return types
```

**Avoid `auto` when:**
```cpp
auto val = 5 / 2;           // Unclear: int or double?
auto proxy = vec[0];        // Proxy types (vector<bool>)
auto ptr = getPtr();        // Type not obvious from context
```

**Common patterns:**
```cpp
auto value           // Copy
auto& value          // Reference (can modify)
const auto& value    // Const reference (read-only, efficient)
auto&& value         // Universal/forwarding reference
auto* ptr            // Explicit pointer (optional, auto infers it)
```

## 🎯 Learning Path

**Recommended order:**
1. Start with `pointers.cpp` to understand raw pointers and manual memory management
2. Move to `smart_pointers.cpp` to see modern automatic memory management
3. Study `std_move.cpp` to understand efficient ownership transfer
4. Explore `auto.cpp` to simplify your modern C++ code

## 🛠️ Compilation Requirements

- **Compiler:** g++ (GCC) or clang++
- **C++ Standard:** 
  - C++14 minimum for `pointers.cpp`, `smart_pointers.cpp`, `std_move.cpp`
  - C++17 for `auto.cpp` (structured bindings)
- **Platform:** Linux, macOS, or Windows (with MinGW/WSL)

## 📝 Code Style

All examples follow these conventions:
- Extensive comments explaining concepts
- Clear section headers with `===` markers
- Practical examples demonstrating real-world usage
- Output statements showing program behavior
- Lifecycle tracking with constructor/destructor messages

## 🚀 Quick Start

```bash
# Clone or navigate to the directory
cd /home/dk/code/02-c++/QRT

# Build all programs
make

# Run all examples
make run-all

# Or run individually
./pointers
./smart_pointers
./std_move
./auto

# Clean up
make clean
```

## 📚 Additional Resources

- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
- [cppreference.com](https://en.cppreference.com/)
- Smart Pointers: [std::unique_ptr](https://en.cppreference.com/w/cpp/memory/unique_ptr), [std::shared_ptr](https://en.cppreference.com/w/cpp/memory/shared_ptr)
- [Move Semantics](https://en.cppreference.com/w/cpp/utility/move)
- [Auto Type Deduction](https://en.cppreference.com/w/cpp/language/auto)

## 💡 Key Takeaways

1. **Prefer smart pointers over raw pointers** in modern C++
2. **Use `unique_ptr` by default**, only use `shared_ptr` when necessary
3. **`std::move` is required for `unique_ptr`**, optional for `shared_ptr`
4. **Use `auto`** to simplify code, but maintain clarity
5. **RAII (Resource Acquisition Is Initialization)** is fundamental to C++ resource management
   - Objects own resources
   - Constructors acquire, destructors release
   - Automatic cleanup prevents leaks
   - Exception-safe by design
6. **Never mix** manual memory management with smart pointers for the same resource
7. **Always use RAII types** for resource management - don't reinvent the wheel

---

*These examples are for educational purposes to demonstrate C++ memory management concepts and modern C++ features.*
