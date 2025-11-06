# 03 - Headers and Libraries

Learn how to organize code with include directories and proper header management.

## What You'll Learn

- Using `include` directories
- `target_include_directories()` command
- PUBLIC vs PRIVATE vs INTERFACE
- Modern CMake target-based approach

## Project Structure

```md
03-headers-and-libraries/
├── README.md
├── CMakeLists.txt
├── src/
│   ├── main.cpp
│   └── string_utils.cpp
└── include/
    └── string_utils.h
```

## Code Explanation

### Target Include Directories

```cmake
target_include_directories(string_app PRIVATE include)
```

**Modern CMake** uses target-based commands:

- `target_include_directories()` - Add include paths
- `target_compile_definitions()` - Add preprocessor definitions
- `target_compile_options()` - Add compiler flags
- `target_link_libraries()` - Link libraries

### Visibility: PUBLIC vs PRIVATE vs INTERFACE

```cmake
target_include_directories(mylib
    PUBLIC include/public      # For users of mylib
    PRIVATE include/private    # Only for building mylib
    INTERFACE include/interface # Only for users, not for building
)
```

**PUBLIC**: Used by both the target and consumers
**PRIVATE**: Used only when building the target
**INTERFACE**: Used only by consumers, not when building

## Example Scenarios

### PRIVATE

```cmake
# string_app needs include/ only for itself
target_include_directories(string_app PRIVATE include)
```

### PUBLIC

```cmake
# mylib needs headers, AND users of mylib need them too
target_include_directories(mylib PUBLIC include)
```

### INTERFACE

```cmake
# Header-only library
add_library(header_only INTERFACE)
target_include_directories(header_only INTERFACE include)
```

## Old vs Modern CMake

### ❌ Old Style (Don't use)

```cmake
include_directories(include)  # Global, affects ALL targets
add_executable(app src/main.cpp)
```

### ✅ Modern Style (Use this)

```cmake
add_executable(app src/main.cpp)
target_include_directories(app PRIVATE include)  # Only affects 'app'
```

## Directory Organization Best Practices

### Option 1: Separate include/

```md
project/
├── include/        # Public headers
│   └── mylib.h
└── src/           # Implementation
    └── mylib.cpp
```

### Option 2: Co-located headers

```md
project/
└── src/
    ├── mylib.h
    └── mylib.cpp
```

### Option 3: Library structure

```md
project/
├── include/
│   └── myproject/  # Namespace folder
│       └── mylib.h
└── src/
    └── mylib.cpp
```

## Building

```bash
mkdir build && cd build
cmake ..
cmake --build .
./string_app
```

## Include Paths

In source files:

```cpp
#include "string_utils.h"  // Relative to include directories
```

CMake adds `-I/path/to/include` automatically!

## Common Issues

### Header not found

```md
fatal error: string_utils.h: No such file or directory
```

**Solution**: Check `target_include_directories()` path

### Wrong include syntax

```cpp
#include <string_utils.h>  // System headers
#include "string_utils.h"  // Project headers (preferred)
```

## Exercise

1. Add a new header file `file_utils.h` in `include/`
2. Implement `file_utils.cpp` in `src/`
3. Add functions for file operations
4. Update CMakeLists.txt
5. Use in main.cpp

## Next Steps

Move to `04-static-library` to learn how to create reusable libraries.
