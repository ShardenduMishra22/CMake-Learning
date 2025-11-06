#include <iostream>
#include <thread>
#include <vector>
#include <chrono>

void worker(int id) {
    std::cout << "Thread " << id << " started" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(100 * id));
    std::cout << "Thread " << id << " finished" << std::endl;
}

int main() {
    std::cout << "CMake find_package() Example - Using Threads" << std::endl;
    std::cout << "=============================================" << std::endl;
    
    const int num_threads = 5;
    std::vector<std::thread> threads;
    
    std::cout << "\nStarting " << num_threads << " threads..." << std::endl;
    
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back(worker, i);
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    std::cout << "\nAll threads completed!" << std::endl;
    
    return 0;
}
