#include <iostream>
#include "HashTable.hpp"

int main() {
    HashTable t;
    t.insert(new Node(10));
    t.insert(new Node(111));   // same bucket as 10
    t.insert(new Node(-7));

    std::cout << t.find(10)->number << ' '
              << t.find(111)->number << ' '
              << t.find(-7)->number << '\n';
    std::cout << (t.find(99) == nullptr) << '\n';
}