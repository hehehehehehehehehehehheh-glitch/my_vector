#include "vector.hpp"
#include <iostream>

int main() {
    

    vector<int> v2 = {1, 2, 3, 4};
    for (auto x : v2) {
        std::cout << x << " ";
    }

    vector<int> v;
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);
    std::cout << "\n";  
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << " ";
    }
    std::cout << "\n";

    

    std::cout << "size=" << v.size() << ", capacity=" << v.capacity() << ", empty=" << v.empty() << "\n";
    vector<int> empty_vec;
    std::cout << "is empty for empty " << empty_vec.empty() << "\n";

    v.pop_back();
    std::cout << "pop_back ";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << " ";
    }
    std::cout << "\n";
    v.clear();
    std::cout << "clear size=" << v.size() << ", empty=" << v.empty() << "\n";   
    return 0;
}