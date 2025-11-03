# Config Parser Exercise

This exercise is part of the **Embedded Systems Reliability Engineer** interview process at **EA Technology**.
It’s designed to evaluate practical C++17 skills — particularly **code safety**, **type correctness**, and **test thinking** — using a realistic, self-contained task.

---

## Overview

You’ve been given a small C++ class, `Config`, that loads simple `key=value` pairs from text into memory.
The implementation compiles and works for trivial cases, but it includes subtle issues with:

- **Ownership and lifetime management**
- **Numeric type safety (narrowing and range checks)**
- **Undefined behaviour in character handling**
- **Input validation and robustness**

Your task is to:
1. **Review and fix** the implementation while keeping the class interface intact.
2. **Add a unit test** to demonstrate your fix.
3. **Be prepared** to discuss your approach with the interview panel.

---

## Project Layout

```
/config_exercise
├── CMakeLists.txt
├── config.h
├── config.cpp
└── tests.cpp
```

### File Descriptions

| File | Purpose |
|------|----------|
| `config.h` | Header for the `Config` class (public API). |
| `config.cpp` | Implementation (contains the deliberate bugs). |
| `tests.cpp` | Catch2 test suite with failing cases for the known issues. |
| `CMakeLists.txt` | Builds the exercise; automatically fetches Catch2 (v3). |

---

## Build Instructions

The project uses **CMake (≥3.14)** and **C++17**.

```bash
# Clone or extract the exercise
cd config_exercise

# Create and enter a build directory
mkdir build && cd build

# Configure the project (CMake will fetch Catch2 automatically)
cmake ..

# Build the test executable
cmake --build . -j

# Run tests
ctest --output-on-failure
```

If everything is set up correctly, the current version will **compile** but several tests will **fail** — this is expected.

---

## What To Do

1. **Fix the defects** in `config.cpp` and, if necessary, adjust private members in `config.h`.  
   - Don’t change the public API.  
   - Apply your usual coding discipline and EA Technology naming conventions (MixedCase functions, lower_snake_case locals, private members with trailing underscore).
2. **Add one additional unit test** that clearly demonstrates a fix or prevents regression.
3. **Keep the solution simple** — favour clarity and correctness over optimisation.
4. Be ready to explain your reasoning, test approach, and what the changes improve.

---

## Expected Outcomes

By the end of the task, your updated version should:
- Handle temporary or short-lived input safely.  
- Reject invalid or out-of-range numeric values instead of silently wrapping them.  
- Avoid undefined behaviour in `<cctype>` functions.  
- Pass all provided tests **plus** your new test.  

---

## Discussion Topics for the Interview

- How you approached finding and proving the issues.
- Trade-offs between copying vs. referencing data .
- Defensive coding strategies for embedded or resource-constrained systems.
- How you ensure correctness through testing and code review.

---

**Good luck, and have fun with the exercise!**  
We’re looking for thoughtful, pragmatic engineers who write safe, maintainable C++ — not just code that “works.”
