#include <iostream>
#include "string_utils.h"

int main() {
    std::string text = "Hello, CMake!";
    
    std::cout << "Original: " << text << std::endl;
    std::cout << "Uppercase: " << to_upper(text) << std::endl;
    std::cout << "Lowercase: " << to_lower(text) << std::endl;
    std::cout << "Reversed: " << reverse_string(text) << std::endl;
    
    std::string word = "level";
    std::cout << "\n'" << word << "' is palindrome? " 
              << (is_palindrome(word) ? "Yes" : "No") << std::endl;
    
    return 0;
}
