#include <iostream>
#include "version.h"
#include "generated_data.h"

#ifdef __has_include
#  if __has_include("python_generated.h")
#    include "python_generated.h"
#    define HAS_PYTHON_GEN
#  endif
#endif

int main() {
    std::cout << "CMake Custom Commands Example" << std::endl;
    std::cout << "==============================" << std::endl;
    
    // From configured template
    std::cout << "\nVersion Information:" << std::endl;
    std::cout << "Project: " << PROJECT_NAME << std::endl;
    std::cout << "Version: " << VERSION_STRING << std::endl;
    std::cout << "Major: " << VERSION_MAJOR << std::endl;
    std::cout << "Minor: " << VERSION_MINOR << std::endl;
    std::cout << "Patch: " << VERSION_PATCH << std::endl;
    
    // From custom command
    std::cout << "\nBuild Information:" << std::endl;
    std::cout << "Built: " << BUILD_TIME << std::endl;
    
    // From Python generator (if available)
#ifdef HAS_PYTHON_GEN
    std::cout << "\nPython Generated Code:" << std::endl;
    std::cout << "Generator: " << Generated::GENERATOR << std::endl;
    std::cout << "Magic Number: " << Generated::MAGIC_NUMBER << std::endl;
    std::cout << "Message: " << Generated::getMessage() << std::endl;
#else
    std::cout << "\nPython generator not available" << std::endl;
#endif
    
    return 0;
}
